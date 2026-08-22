/**============================================================================
Name        : application.cpp
Created on  : 19.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : application.cpp
============================================================================**/

/*
    Application implementation.
    Application constructs and wires the market-data components.

    Data Flow:

        BinanceMarketDataSource
                 |
                 | raw message
                 v
        MarketDataMessageHandler
                 |
                 v
        BinanceMarketDataParser
                 |
                 | BookUpdate
                 v
             BookBuilder
                 |
                 v
             OrderBook
                 |
                 | MarketEvent
                 v
        MarketEventDispatcher
                 |
                 +------------------+
                 |                  |
                 v                  v
              Strategy           Recorder

    Application does not process market-data events itself. It only creates
    the components and establishes their relationships.
*/

#include "application.hpp"
#include "json_config_loader.hpp"

namespace
{
    using trading::config::Error;
    using trading::config::Config;
    using trading::config::JsonConfigLoader;

    [[nodiscard]]
    Config loadConfig(const std::filesystem::path& configPath)
    {
        if (const std::expected<Config, Error> result = JsonConfigLoader::load(configPath))
            return *result;
        throw std::runtime_error {"Failed to load configuration: " +configPath.string()};
    }
}

namespace trading::app
{
    Application::Application(const std::filesystem::path& configPath):
        config { loadConfig(configPath) },
        orderBook {},
        recorder {},
        position { config.instrument },
        riskManager { config.riskLimits },
        strategy {
            config.strategy.thresholdNumerator,
            config.strategy.thresholdDenominator
        },
        binanceExecutionGateway {},
        orderManager { binanceExecutionGateway, riskManager, position },
        strategyExecutor { orderManager, Quantity { 100'000'000 } },
        marketEventHandler { strategy, strategyExecutor, recorder },
        bookBuilder { InstrumentId { 1 }, orderBook, marketEventHandler },
        marketDataParser {},
        marketDataMessageHandler { marketDataParser, bookBuilder },
        marketDataSource {}
    {
        configureMarketData();
    }

    Application::~Application()
    {
        stop();
    }

    void Application::configureMarketData()
    {
        marketDataSource.setMessageHandler(marketDataMessageHandler);
    }

    void Application::start()
    {
        if (running)
            return;

        running = true;
        marketDataSource.start();
    }

    void Application::stop()
    {
        if (!running)
            return;

        marketDataSource.stop();
        running = false;
    }
}