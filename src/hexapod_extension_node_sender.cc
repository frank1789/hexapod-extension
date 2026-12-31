///
///

#include "hexapod_extension_node_sender.h"

#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

namespace godot {

void NodeSender::_bind_methods() {
  ClassDB::bind_static_method("NodeSender", D_METHOD());
  ClassDB::bind_method(D_METHOD());
}

} // namespace godot
