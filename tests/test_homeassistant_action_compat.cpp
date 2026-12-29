#include "../components/smart_display/homeassistant_action_compat.h"
#include <cassert>

struct Request { unsigned call_id = 42; };
struct OldServer {
  int sent = 0, registered = 0;
  template<typename Callback> void register_action_response_callback(unsigned id, Callback) {
    assert(id == 42 && sent == 0); ++registered;
  }
  void send_homeassistant_action(Request &) { assert(registered == 1); ++sent; }
};
struct NewServer {
  int sent = 0, registered = 0;
  bool send_result = false, callback_sent = true;
  bool send_homeassistant_action(Request &) { ++sent; return send_result; }
  template<typename Callback> void register_action_response_callback(unsigned id, bool result, Callback) {
    assert(id == 42 && sent == 1); ++registered; callback_sent = result;
  }
};
int main() {
  Request request;
  OldServer old;
  homeassistant_action_compat::send_watched(&old, request, [] {}, 0);
  assert(old.sent == 1 && old.registered == 1);
  for (bool result : {false, true}) {
    NewServer modern; modern.send_result = result;
    homeassistant_action_compat::send_watched(&modern, request, [] {}, 0);
    assert(modern.sent == 1 && modern.registered == 1 && modern.callback_sent == result);
  }
}
