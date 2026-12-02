/*
 * Copyright (c) 2026, Oracle and/or its affiliates. All rights reserved.
 * Copyright (c) 2026, IBM. All rights reserved.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * This code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 only, as
 * published by the Free Software Foundation.
 *
 * This code is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * version 2 for more details (a copy is included in the LICENSE file that
 * accompanied this code).
 *
 * You should have received a copy of the GNU General Public License version
 * 2 along with this work; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 * Please contact Oracle, 500 Oracle Parkway, Redwood Shores, CA 94065 USA
 * or visit www.oracle.com if you need additional information or have any
 * questions.
 *
 */

#include "runtime/addressDeclarations.hpp"
#include "runtime/addressDeclarations.inline.hpp"


const char* AddressDeclarations::state_name(AddressState state) {
  switch (state) {
  case UNINIT:
    return "UNINIT";
  case LITERAL:
    return "LITERAL";
  case COMPUTED_UNINIT:
    return "COMPUTED_UNINIT";
  case COMPUTED:
    return "COMPUTED";
  default:
    assert(false, "Should not see AddressState %d", (int)state);
    ShouldNotReachHere();
  }
}

#define LITERAL_NAME_CASE(_class, _method)      \
  case LITERAL_ID(_class, _method) :            \
  {                                             \
    return LITERAL_NAME(_class, _method);       \
  }

#define COMPUTED_NAME_CASE(_name, _init_default)   \
  case COMPUTED_ID(_name, _init_default) :              \
  {                                                     \
    return COMPUTED_NAME(_name, _init_default);         \
  }

const char* AddressDeclarations::address_name(AddressId id) {
  switch (id) {
    ADDRESSES_DO(LITERAL_NAME_CASE, COMPUTED_NAME_CASE)
  default:
      ShouldNotReachHere();
  }
};

#undef COMPUTED_NAME_CASE
#undef LITERAL_NAME_CASE

void init_addresses() {
  AddressDeclarations::init_addresses();
}

AddressDeclarations::AddressInfo
AddressDeclarations::_address_info[NUM_ADDRESSIDS];

#define LITERAL_INITIALIZE(_class, _method)                             \
  {                                                                     \
    AddressId _id = LITERAL_ID(_class, _method);                       \
    assert(_address_info[_id]._state == UNINIT, "must be");            \
    _address_info[_id]._state = LITERAL;                               \
    _address_info[_id]._value = LITERAL_FN(_class, _method);   \
  }

#define COMPUTED_INITIALIZE(_name, _init_default)                       \
  {                                                                     \
    AddressId _id = COMPUTED_ID(_name, _init_default);                 \
    assert(_address_info[_id]._state == UNINIT, "must be");            \
    address _value = (address)(_init_default);                          \
    AddressState _state = (_value == nullptr ? COMPUTED_UNINIT : COMPUTED); \
    _address_info[_id]._state = _state;                                \
    _address_info[_id]._value = _value;                                \
  }

void AddressDeclarations::init_addresses() {
  ADDRESSES_DO(LITERAL_INITIALIZE, COMPUTED_INITIALIZE)
    }

#undef COMPUTED_INITIALIZE
#undef LITERAL_INITIALIZE

AddressDeclarations::AddressInfo* AddressDeclarations::get_address_info(AddressId id) {
  assert(id > NO_ADDRESSID && id < NUM_ADDRESSIDS,
         "Invalid id %d", (int)id);
  return _address_info + (int)id;
}

address AddressDeclarations::target(AddressId id) {
  AddressInfo* info = get_address_info(id);
  assert(info->inited(), "cannot access uninitialized address for %s", address_name(id));
  // inited ==> _value != nullptr
  return info->_value;
}

void AddressDeclarations::add_literal(AddressId id, address value) {
  AddressInfo* info = get_address_info(id);
  assert(info->_state == UNINIT,
         "cannot reassign address %s already initialised to state %s",
         address_name(id), state_name(info->_state));
  assert(value != nullptr, "cannot initialize address %s with null value", address_name(id));
  info->_state = LITERAL;
  info->_value = value;
}

void AddressDeclarations::add_computed(AddressId id, address init_value) {
  AddressInfo* info = get_address_info(id);
  assert(info->_state == UNINIT || info->_state == COMPUTED_UNINIT,
         "cannot reassign address %s already initialised to state %s",
         address_name(id), state_name(info->_state));
  if (init_value == nullptr) {
    if (info->_state == UNINIT) {
      // allow null for the early initialization assignment so that a
      // reassign is possible later during bootstrap
      info->_state = COMPUTED_UNINIT;
    } else if (info->_state == COMPUTED_UNINIT) {
      // must have a non-null reassignment
      assert(init_value != nullptr,
             "cannot reassign COMPUTED_UNINIT address %s to a null value",
             address_name(id));
      ShouldNotReachHere();
    }
  } else {
    info->_state = COMPUTED;
    info->_value = init_value;
  }
}
