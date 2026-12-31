///
///

#include "hexapod_extension_node_sender.h"

#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

namespace godot {

void NodeSender::_bind_methods() {
  // ClassDB::bind_static_method("NodeSender", D_METHOD());
  ClassDB::bind_method(D_METHOD("stop"), &NodeSender::Stop);
  ClassDB::bind_method(D_METHOD("init", "address", "socket_type",
                                "connection_mode", "socket_filter"),
                       &NodeSender::Init);
}

void NodeSender::Init(String address, int socket_type, int connection_mode,
                      String socket_filter, bool auto_start) {
  address_ = address.utf8().get_data();
  socket_type_ = static_cast<SocketType>(socket_type);
  connection_mode_ = static_cast<ConnectionMode>(connection_mode);
  auto_start_ = auto_start;

  if (connection_mode_ == ConnectionMode::BIND) {
    socket_.bind(address_);
  } else if (connection_mode_ == ConnectionMode::CONNECT) {
    socket_.connect(address_);
  } else {
    const auto err_msg = "";
    UtilityFunctions::push_error(err_msg);
  }

  if (socket_type_ == SocketType::SUB) {
    socket_.set(
        zmq::sockopt::subscribe,
        zmq::buffer(socket_filter.utf8().get_data(), socket_filter.length()));
    const auto msg = "";
    UtilityFunctions::print(msg);
  } else {
    const auto msg = "";
    UtilityFunctions::print(msg);
  }
}

void NodeSender::Stop() {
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
