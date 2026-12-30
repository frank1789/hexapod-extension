///
///
///

#ifndef HEXAPOD_EXTENSION_REGISTER_TYPES_H_
#define HEXAPOD_EXTENSION_REGISTER_TYPES_H_

#include <godot_cpp/core/class_db.hpp>

namespace godot {

void gdextension_initialize(ModuleInitializationLevel p_level);
void gdextension_terminate(ModuleInitializationLevel p_level);

}  // namespace godot

#endif /* HEXAPOD_EXTENSION_REGISTER_TYPES_H_ */
