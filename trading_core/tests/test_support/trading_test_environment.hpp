/**============================================================================
Name        : trading_test_environment.hpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : trading_test_environment.hpp
============================================================================**/

#ifndef FINANCETECHNOLOGYPROJECTS_TRADING_TEST_ENVIRONMENT_HPP
#define FINANCETECHNOLOGYPROJECTS_TRADING_TEST_ENVIRONMENT_HPP

#include "trading_test_configuration.hpp"
#include "test_market_data_parser.hpp"
#include "mock_execution_gateway.hpp"

#include "book_builder.hpp"
#include "market_data_message_handler.hpp"
#include "market_event_handler.hpp"
#include "order_book.hpp"

#include "imbalance_strategy.hpp"
#include "strategy_executor.hpp"

#include "order_manager.hpp"
#include "position_manager.hpp"
#include "risk_manager.hpp"
#include "trade_recorder.hpp"

namespace trading::testing
{
    class TradingTestEnvironment final
    {
    public:
        explicit TradingTestEnvironment(const TradingTestConfiguration& configuration = {});

        TradingTestEnvironment(const TradingTestEnvironment&) = delete;
        TradingTestEnvironment& operator=(const TradingTestEnvironment&) = delete;

        TradingTestEnvironment(TradingTestEnvironment&&) = delete;
        TradingTestEnvironment& operator=(TradingTestEnvironment&&) = delete;

        TestMarketDataParser parser;
        MockExecutionGateway executionGateway;

        position::PositionManager positionManager;
        risk::RiskManager riskManager {};
        recording::TradeRecorder recorder;
        market_data::OrderBook orderBook;

        execution::OrderManager orderManager;

        strategy::ImbalanceStrategy strategy;
        strategy::StrategyExecutor strategyExecutor;

        market_data::MarketEventHandler marketEventHandler;
        market_data::BookBuilder bookBuilder;
        market_data::MarketDataMessageHandler messageHandler;

        InstrumentId instrument;
        Quantity orderQuantity;
    };
}

#endif //FINANCETECHNOLOGYPROJECTS_TRADING_TEST_ENVIRONMENT_HPP
