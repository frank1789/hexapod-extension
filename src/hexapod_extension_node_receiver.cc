///
///

#include "hexapod_extension_node_receiver.h"

#include <godot_cpp/classes/mutex.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

namespace godot {

void NodeReceiver::_bind_methods() {
  classDB::bind_static_method("NodeReceiver", D_METHOD());
  classDB::bind_method(D_METHOD());
}

} // namespace godot
