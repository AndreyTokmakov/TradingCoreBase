/**============================================================================
Name        : test_market_data_parser.hpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : test_market_data_parser.hpp
============================================================================**/

#ifndef FINANCETECHNOLOGYPROJECTS_TEST_MARKET_DATA_PARSER_HPP
#define FINANCETECHNOLOGYPROJECTS_TEST_MARKET_DATA_PARSER_HPP

#include "market_data_parser.hpp"

#include <vector>

namespace trading::testing
{
    class TestMarketDataParser final : public market_data::IMarketDataParser
    {
    public:
        void addMessage(market_data::BookUpdates updates);

        void clear() noexcept;

        [[nodiscard]]
        market_data::ParseResult parse(std::string_view message,
                                       market_data::BookUpdates& bookUpdates) const override;

    private:
        std::vector<market_data::BookUpdates> messages;
        mutable std::size_t messageIndex { 0 };
    };
}

#endif //FINANCETECHNOLOGYPROJECTS_TEST_MARKET_DATA_PARSER_HPP
