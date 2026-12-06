/* Copyright (c) 2017-2026, Hans Erik Thrane */

#pragma once

#include <string>

#include "roq/cancel_all_orders.hpp"
#include "roq/cancel_order.hpp"
#include "roq/create_order.hpp"
#include "roq/modify_order.hpp"

#include "roq/server/oms/batch.hpp"
#include "roq/server/oms/order.hpp"
#include "roq/server/oms/ref_data.hpp"

#include "roq/okx/protocol/json/stp_mode.hpp"
#include "roq/okx/protocol/json/trade_mode.hpp"

namespace roq {
namespace okx {
namespace protocol {
namespace json {

struct Encoder final {
  static std::string_view batch_orders(
      std::string &buffer, server::oms::Batch const &, TradeMode, StpMode, std::string_view const &price_amend_type, std::string_view const &margin_currency);

  static std::string_view batch_orders(
      std::string &buffer,
      CreateOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      TradeMode,
      StpMode,
      std::string_view const &price_amend_type,
      std::string_view const &margin_currency);

  static std::string_view batch_amend_orders(
      std::string &buffer,
      ModifyOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id,
      std::string_view const &price_amend_type);

  static std::string_view batch_cancel_orders(
      std::string &buffer,
      roq::CancelOrder const &,
      server::oms::Order const &,
      server::oms::RefData const &,
      std::string_view const &request_id,
      std::string_view const &previous_request_id);

  static std::string_view batch_cancel_orders(
      std::string &buffer,
      CancelAllOrders const &,
      std::string_view const &request_id,
      std::span<std::pair<int64_t, std::string_view>> const &external_security_id_and_order_id);
};

}  // namespace json
}  // namespace protocol
}  // namespace okx
}  // namespace roq
