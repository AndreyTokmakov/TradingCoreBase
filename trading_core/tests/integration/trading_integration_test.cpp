/**============================================================================
Name        : trading_integration_test.cpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : Trading pipeline integration test.
============================================================================**/

#include "test_support/testing.hpp"
#include "test_support/trading_test_environment.hpp"

namespace
{
    using trading::market_data::OrderBook;
    using trading::market_data::BookUpdate;

    using trading::Price;
    using trading::Quantity;
    using testing::Assert;
    using trading::SequenceNumber;
    using trading::Side;

    using trading::testing::TradingTestEnvironment;
    using trading::testing::TradingTestConfiguration;

    void applyInitialSnapshot(const TradingTestEnvironment& environment)
    {
        const OrderBook::Levels bids {
            { Price { 60000 }, Quantity { 100 } }
        };

        const OrderBook::Levels asks {
            { Price { 60001 }, Quantity { 1 } }
        };

        const bool applied = environment.bookBuilder.applySnapshot(
            trading::SequenceNumber { 0 },
            bids,
            asks,
            trading::Timestamp { 1000 }
        );

        Assert(applied,"Initial order book snapshot must be applied");
        Assert(environment.orderBook.isValid(),"OrderBook must be valid after snapshot");
    }

    void addMarketData(TradingTestEnvironment& environment)
    {
        environment.parser.addMessage({
            BookUpdate {
                .instrument = environment.instrument,
                .sequence = SequenceNumber { 1 },
                .exchangeTimestamp = trading::Timestamp { 1001 },
                .side = Side::Buy,
                .price = Price { 60000 },
                .quantity = Quantity { 100 }
            }
        });

        environment.parser.addMessage({
            BookUpdate {
                .instrument = environment.instrument,
                .sequence = SequenceNumber { 2 },
                .exchangeTimestamp = trading::Timestamp { 1002 },
                .side = Side::Sell,
                .price = Price { 60001 },
                .quantity = Quantity { 1 }
            }
        });

        environment.parser.addMessage({
            BookUpdate {
                .instrument = environment.instrument,
                .sequence = SequenceNumber { 3 },
                .exchangeTimestamp = trading::Timestamp { 1003 },
                .side = Side::Sell,
                .price = Price { 60002 },
                .quantity = Quantity { 1 }
            }
        });
    }
}

void trading_integration_test()
{
    TradingTestEnvironment environment { TradingTestConfiguration {
        .instrument = trading::InstrumentId { 1 },
        .orderQuantity = Quantity { 1 },
        .thresholdNumerator = 7,
        .thresholdDenominator = 10
    }};

    applyInitialSnapshot(environment);
    addMarketData(environment);

    environment.messageHandler.onMessage("market-data-1");
    environment.messageHandler.onMessage("market-data-2");
    environment.messageHandler.onMessage("market-data-3");

    std::cout << environment.recorder.marketEventCount() << std::endl;
    Assert(environment.recorder.marketEventCount() == 4,"Three MarketEvents must be produced");
    Assert(environment.executionGateway.hasOrder(),"Strategy must eventually send an order to execution gateway");
    Assert(environment.executionGateway.orderCount() == 4,"Three orders must be submitted");

    const trading::execution::Order& order = environment.executionGateway.lastOrder();

    Assert(order.clientOrderId == trading::OrderId { 4 },"Last order must have client order ID 4");
    Assert(order.instrument == environment.instrument,"Order instrument must match configured instrument");
    Assert(order.side == trading::Side::Buy,"Strong bid imbalance must produce Buy order");
    Assert(order.type == trading::OrderType::Limit,"StrategyExecutor must create a Limit order");
    Assert(order.quantity == environment.orderQuantity,"Order quantity must match StrategyExecutor configuration");
    Assert(order.price == Price { 60001 },"Buy order must use best ask price");
    Assert(order.status == trading::OrderStatus::New,"Newly submitted order must have New status");
}