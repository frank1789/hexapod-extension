///
///

#include "hexapod_extension_node_receiver.h"

#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

namespace godot {

void NodeReceiver::_bind_methods() {
  // ClassDB::bind_static_method("NodeReceiver", D_METHOD());
  ClassDB::bind_method(D_METHOD("stop"), &NodeReceiver::Stop);
  ClassDB::bind_method(D_METHOD("init", "address", "socket_type",
                                "connection_mode", "socket_filter"),
                       &NodeReceiver::Init);
}

void NodeReceiver::Init(String address, int socket_type, int connection_mode,
                        String socket_filter, bool auto_start) {
  address_ = address.utf8().get_data();
  socket_type_ = static_cast<SocketType>(socket_type);
  connection_mode_ = static_cast<ConnectionMode>(connection_mode);
  auto_start_ = auto_start;
}

void NodeReceiver::Stop() {
  if (is_run_.is_set()) {
    if (thread_.is_valid()) {
      thread_->wait_to_finish();
    }
    is_run_.set_to(false);
  }
  socket_.close();
  context_.close();
}

}  // namespace godot
