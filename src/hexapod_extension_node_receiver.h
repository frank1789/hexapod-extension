///
///

#ifndef HEXAPOD_EXTENSION_NODE_RECEIVER_H_
#define HEXAPOD_EXTENSION_NODE_RECEIVER_H_

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>
#include <godot_cpp/templates/mutex.hpp>
#include <zmq.hpp>

#include "hexapod_extension_enum_types.h"

namespace godot {

class NodeReceiver : public Node {
  GDCLASS(NodeReceiver, Node)

 public:
  static String socket_type_to_string(int socket_type);
  static String connection_mode_to_string(int connection_mode);

  NodeReceiver();
  ~NodeReceiver() noexcept = default;

  void Init(String address, int socket_type, int connection_mode,
            String socket_filter, bool auto_start);

  void Stop();

 protected:
  static void _bind_methods();

 private:
  zmq::context_t context_;
  zmq::socket_t socket_;
  Ref<Thread> thread_;
  Ref<Mutex> mutex_;
  std::string address_;
  SocketType socket_type_;
  ConnectionMode connection_mode_;
  bool auto_start_{false};
  SafeFlag is_run_{false};
};

}  // namespace godot

#endif  // HEXAPOD_EXTENSION_NODE_RECEIVER_H_
