///
///

#ifndef HEXAPOD_EXTENSION_NODE_RECEIVER_H_
#define HEXAPOD_EXTENSION_NODE_RECEIVER_H_

#include <zmq.hpp>

#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

namespace godot {

class NodeReceiver : public Node {
  GDCLASS(NodeReceiver, Node)

public:
  static String socket_type_to_string(int socket_type);
  static String connection_mode_to_string(int connection_mode);

  NodeReceiver();
  ~NodeReceiver() noexcept = default;

protected:
  static void _bind_methods();

private:
};

} // namespace godot

#endif // HEXAPOD_EXTENSION_NODE_RECEIVER_H_
