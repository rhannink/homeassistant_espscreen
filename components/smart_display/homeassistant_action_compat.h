#pragma once
#include <utility>

namespace homeassistant_action_compat {
// ESPHome 2026.12 reports failed sends to the callback. Earlier versions register
// before sending and have no send result. Keep both paths free of duplicate sends.
template<typename Server, typename Request, typename Callback>
auto send_watched(Server *server, Request &request, Callback callback, int)
    -> decltype(server->register_action_response_callback(request.call_id, true, callback), void()) {
  const bool sent = server->send_homeassistant_action(request);
  server->register_action_response_callback(request.call_id, sent, std::move(callback));
}
template<typename Server, typename Request, typename Callback>
void send_watched(Server *server, Request &request, Callback callback, long) {
  server->register_action_response_callback(request.call_id, std::move(callback));
  server->send_homeassistant_action(request);
}
}  // namespace homeassistant_action_compat
