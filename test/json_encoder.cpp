/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include <catch2/catch_all.hpp>

#include "roq/okx/protocol/json/encoder.hpp"

using namespace roq;
using namespace roq::okx;

using namespace std::literals;
using namespace std::chrono_literals;

using namespace Catch::literals;

// === HELPERS ===

namespace {
auto create_create_order(Side side, double quantity, double price) {
  auto create_order = CreateOrder{
      .account = "A1"sv,
      .order_id = 1234,
      .exchange = "okx"sv,
      .symbol = "ABC"sv,
      .side = side,
      .position_effect = {},
      .margin_mode = {},
      .quantity_type = {},
      .max_show_quantity = NaN,
      .order_type = OrderType::LIMIT,
      .time_in_force = TimeInForce::GTC,
      .execution_instructions = {},
      .execution_destination = {},
      .request_template = {},
      .quantity = quantity,
      .price = price,
      .stop_price = NaN,
      .leverage = NaN,
      .routing_id = {},
      .strategy_id = {},
      .release_time_utc = {},
  };
  return create_order;
}

auto create_modify_order(double quantity, double price) {
  auto modify_order = ModifyOrder{
      .account = "A1"sv,
      .order_id = 1234,
      .request_template = {},
      .quantity = quantity,
      .price = price,
      .routing_id = {},
      .version = {},
      .conditional_on_version = {},
      .release_time_utc = {},
  };
  return modify_order;
}

auto create_oms_order(double quantity, double price) {
  auto order = server::oms::Order{
      .user_id = {},
      .stream_id = {},
      .account = {},
      .order_id = {},
      .exchange = "binance"sv,
      .symbol = "BTC"sv,
      .side = Side::BUY,
      .position_effect = {},
      .margin_mode = {},
      .quantity_type = {},
      .max_show_quantity = {},
      .order_type = {},
      .time_in_force = {},
      .execution_instructions = {},
      .execution_destination = {},
      .create_time_utc = {},
      .update_time_utc = {},
      .external_account = {},
      .external_order_id = "oid:1234"sv,
      .client_order_id = {},
      .order_status = {},
      .quantity = quantity,
      .price = price,
      .stop_price = {},
      .leverage = NaN,
      .risk_exposure = {},
      .remaining_quantity = {},
      .traded_quantity = {},
      .average_traded_price = {},
      .last_traded_price = {},
      .last_traded_quantity = {},
      .last_liquidity = {},
      .routing_id = {},
      .max_request_version = {},
      .max_response_version = {},
      .max_accepted_version = {},
      .security_type = {},
      /*
      .quantity_precision{
          .increment = 0.1,
          .precision = Precision::_1,
      },
      .price_precision{
          .increment = 0.01,
          .precision = Precision::_2,
      },
      */
      .update_type = {},
      .user = {},
      .strategy_id = {},
  };
  return order;
}

auto create_ref_data() {
  auto ref_data = server::oms::RefData{
      .security_type = {},
      .external_security_id = {},
      .multiplier = NaN,
      .quantity = {},
      .price = {},
      .has_tick_size_steps = false,
  };
  ref_data.quantity = {
      .increment = 0.1,
      .precision = Precision::_1,
  };
  ref_data.price = {
      .increment = 0.01,
      .precision = Precision::_2,
  };
  return ref_data;
}
}  // namespace

// === IMPLEMENTATION ===

TEST_CASE("create_order", "[json_encoder]") {
  std::string buffer;
  auto create_order = create_create_order(Side::BUY, 1.0, 1.0);
  auto order = create_oms_order(1.0, 1.0);
  auto ref_data = create_ref_data();
  auto request_id = "1234"sv;
  auto create = server::oms::Create{
      .order = order,
      .ref_data = ref_data,
      .create_order = create_order,
      .request_id = request_id,
  };
  TraceInfo trace_info;
  Trace event{trace_info, create};
  auto result = protocol::json::Encoder::batch_orders(buffer, event, protocol::json::TradeMode::CROSS, {}, "1"sv, "BTC"sv);
  CHECK(
      result == R"({)"
                R"("id":"1234",)"
                R"("op":"batch-orders",)"
                R"("args":[{)"
                R"("clOrdId":"1234",)"
                R"("tdMode":"cross",)"
                R"("posSide":"net",)"
                R"("instIdCode":0,)"
                R"("side":"buy",)"
                R"("ordType":"limit",)"
                R"("reduceOnly":false,)"
                R"("sz":"1.0",)"
                R"("px":"1.00",)"
                R"("pxAmendType":"1",)"
                R"("ccy":"BTC")"
                R"(})"
                R"(])"
                R"(})"sv);
}

TEST_CASE("modify_order", "[json_encoder]") {
  std::string buffer;
  auto modify_order = create_modify_order(1.0, 1.0);
  auto order = create_oms_order(1.0, 1.0);
  auto ref_data = create_ref_data();
  auto request_id = "1234"sv;
  auto previous_request_id = "2345"sv;
  auto modify = server::oms::Modify{
      .order = order,
      .ref_data = ref_data,
      .modify_order = modify_order,
      .request_id = request_id,
      .previous_request_id = previous_request_id,
  };
  TraceInfo trace_info;
  Trace event{trace_info, modify};
  auto result = protocol::json::Encoder::batch_amend_orders(buffer, event, "0"sv);
  CHECK(
      result == R"({)"
                R"("id":"1234",)"
                R"("op":"batch-amend-orders",)"
                R"("args":[{)"
                R"("ordId":"oid:1234",)"
                R"("instIdCode":0,)"
                R"("reqId":"1234",)"
                R"("newSz":"1.0",)"
                R"("newPx":"1.00",)"
                R"("pxAmendType":"0")"
                R"(})"
                R"(])"
                R"(})"sv);
}

TEST_CASE("cancel_all_orders_1", "[json_encoder]") {
  std::string buffer;
  CancelAllOrders cancel_all_orders;
  std::vector<std::pair<int64_t, std::string_view>> symbol_and_external_order_id{{
      {123, "order_id:1234"sv},
  }};
  auto result = protocol::json::Encoder::batch_cancel_orders(buffer, cancel_all_orders, "1234"sv, symbol_and_external_order_id);
  CHECK(
      result == R"({)"
                R"("id":"1234",)"
                R"("op":"batch-cancel-orders",)"
                R"("args":[{)"
                R"("instIdCode":123,)"
                R"("ordId":"order_id:1234")"
                R"(})"
                R"(])"
                R"(})"sv);
}

TEST_CASE("cancel_all_orders_2", "[json_encoder]") {
  std::string buffer;
  CancelAllOrders cancel_all_orders;
  std::vector<std::pair<int64_t, std::string_view>> symbol_and_external_order_id{{
      {123, "order_id:1234"sv},
      {234, "order_id:2345"sv},
  }};
  auto result = protocol::json::Encoder::batch_cancel_orders(buffer, cancel_all_orders, "1234"sv, symbol_and_external_order_id);
  CHECK(
      result == R"({)"
                R"("id":"1234",)"
                R"("op":"batch-cancel-orders",)"
                R"("args":[{)"
                R"("instIdCode":123,)"
                R"("ordId":"order_id:1234")"
                R"(},{)"
                R"("instIdCode":234,)"
                R"("ordId":"order_id:2345")"
                R"(})"
                R"(])"
                R"(})"sv);
}
