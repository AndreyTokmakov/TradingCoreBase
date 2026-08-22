/**============================================================================
Name        : test_market_data_parser.сpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : test_market_data_parser.сpp
============================================================================**/

#include "test_market_data_parser.hpp"

#include <utility>

namespace trading::testing
{
    void TestMarketDataParser::addMessage(market_data::BookUpdates updates)
    {
        messages.push_back(std::move(updates));
    }

    void TestMarketDataParser::clear() noexcept
    {
        messages.clear();
        messageIndex = 0;
    }

    market_data::ParseResult
    TestMarketDataParser::parse(const std::string_view,
                                market_data::BookUpdates& bookUpdates) const
    {
        bookUpdates.clear();
        if (messageIndex >= messages.size())
            return market_data::ParseResult::InvalidJson;
        bookUpdates = messages[messageIndex++];
        return {};
    }
}
