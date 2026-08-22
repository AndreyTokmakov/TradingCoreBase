/**============================================================================
Name        : trading_test_environment.сpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : trading_test_environment.сpp
============================================================================**/

#include "trading_test_environment.hpp"

namespace trading::testing
{
    TradingTestEnvironment::TradingTestEnvironment(const TradingTestConfiguration& configuration):
        orderManager {
            executionGateway, riskManager, positionManager
        },
        strategy {
            configuration.thresholdNumerator,
            configuration.thresholdDenominator
        },
        strategyExecutor {
            orderManager, configuration.orderQuantity
        },
        marketEventHandler {
            strategy, strategyExecutor, recorder
        },
        bookBuilder {
            configuration.instrument, orderBook, marketEventHandler
        },
        messageHandler {
            parser, bookBuilder
        },
        instrument {
            configuration.instrument
        },
        orderQuantity {
            configuration.orderQuantity
        }
    {
    }
}
