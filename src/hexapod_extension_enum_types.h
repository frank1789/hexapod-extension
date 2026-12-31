///

#ifndef HEXAPOD_EXTENSION_ENUM_TYPES_H_
#define HEXAPOD_EXTENSION_ENUM_TYPES_H_

#include <cstdint>

enum class SocketType : std::uint16_t {
  PUB = 1,
  SUB = 2,
  REQ = 3,
  REP = 4,
  DEALER = 5,
  ROUTER = 6,
  PULL = 7,
  PUSH = 8,
  XPUB = 9,
  XSUB = 10,
  STREAM = 11
};

enum class ConnectionMode : std::uint16_t {
  BIND = 1,
  CONNECT = 2,
};

#endif  // HEXAPOD_EXTENSION_ENUM_TYPES_H_
