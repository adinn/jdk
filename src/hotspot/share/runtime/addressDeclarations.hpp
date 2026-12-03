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
#ifndef ADDRESS_DECLARATIONS_HPP
#define ADDRESS_DECLARATIONS_HPP

#include "utilities/globalDefinitions.hpp"
#include "utilities/macros.hpp"

// Template macro ADDRESSES_DO can be used to declare and thereby
// enable management of symbolic, enumerated references to foreign
// code and data addresses that might need to be embedded as a numeric
// value in generated code. Its primary purposes is to generate an
// enumeration type 'AddressId' recognised by the macro assembler
// types 'ExternalAddress'and RuntimeAddress. The latter two types
// provide the only standard, public API for code generators to pass a
// foreign numeric address value that needs to appear in code to a
// macro-assembler method as a load/store or call target. A third,
// special macro assembler type RawAddress does accept a pointer
// (address) as argument but is provided only for use in a few special
// cases.
//
// The template macro employs two macros as arguments which are used
// to generate management APIs and data for two different types of
// address:
//
// 1. declare a foreign method or function whose address might be
// embedded as a numeric value in generated code
//
//   do_literal(_class, _method)
//
//   _class is the name of the class or (single) top level namespace
//   within whose scope the method lies or can be left empty for
//   functions at outer scope
//
//   _method is the name of the relevant method or function
//
//  The relevant method/function address may be symbolically
//  identified and passed to ExternalAddress or RuntimeAdress using a
//  generated AddressId enum tag that results from substituting the
//  arguments into the following template '<_class>_<_method>_Id'.
//
// Example
//
//   do_literal(SharedRuntime, exception_handler_for_return_address)
//
// Resulting emum tag
//
//    enum AddressId {
//      . . .
//      SharedRuntime_exception_handler_for_return_address_id,
//      . . .
//    };
//
// Code generator usage
//
//    __ call_VM_leaf(SharedRuntime_exception_handler_for_return_address_id, rthread, c_rarg1);
//
//  Note that only one declaration is allowed for any given unique
//  pairing of _class and _method names
//
// 2. declare and name a computed foreign address which might be embedded
// as a numeric value in generated code.
//
//   do_computed(_name, _init_default)
//
//   _name is a unique name identifying some specific computed address
//   different from all other declared computed address names.
//
//   _init_default is an expression of type address evaluated at a
//   well-known point during bootstrap. If it evaluates to non-null
//   (!= nullptr) the result is used to perform a one-off
//   initialization of the symbolic address referenced by the
//   generated enum. The correesponding AddressId is then available ot
//   be used o construct an ExternalAddress or RuntimeAddress.  If
//   instead it evaluates to nullptr then any subsequent attempt to
//   reference the corrresponding address by passing the associated
//   tag to constructor ExternalAddress(AddressId) or
//   RuntimeAddress(AddressId) will fail unless an explicit one-off
//   initialization has been performed by via a call to
//   AddressDeclarations.init(AddressId, address).
//
// Example
//
//   do_literal(ZBarrier_load_barrier_on_oop_field_preloaded,
//              ZBarrierSetRuntime::load_barrier_on_oop_field_preloaded_addr())
//
// Resulting emum tag
//
//    enum AddressId {
//      . . .
//      ZBarrier_load_barrier_on_oop_field_preloaded_id,
//      . . .
//    };
//
//
// Code generator usage
//
//    __ lea(rscratch1, RuntimeAddress(ZBarrier_load_barrier_on_oop_field_preloaded_id));
//
// 'AddressId' has removed public constructor
// 'AddressId(address)'. Instead it provides the new constructor
// 'AddressId(AddressId) and method init(AddressId, address). The
// latter will assert if initialization has already occurred for the
// supplied AddressId (that included the case where the id identifies
// a literal address).
//

#ifdef COMPILER1
#define COMPILER1_ONLY(X) X
#else
#define COMPILER1_ONLY(X)
#endif

#ifdef COMPILER2
#define COMPILER2_ONLY(X) X
#else
#define COMPILER2_ONLY(X)
#endif

#define ADDRESSES_DO(do_literal, do_computed)                           \
                                                                        \
  /* literal addresses */                                               \
  do_literal(BarrierSetNMethod, nmethod_stub_entry_barrier)             \
  do_literal(Continuation, prepare_thaw)                                \
  do_literal(Deoptimization, fetch_unroll_info)                         \
  do_literal(Deoptimization, popframe_preserve_args)                    \
  COMPILER2_ONLY(do_literal(Deoptimization, uncommon_trap))             \
  do_literal(Deoptimization, unpack_frames)                             \
  do_literal(DowncallLinker, capture_state_post)                        \
  do_literal(DowncallLinker, capture_state_pre)                         \
  G1GC_ONLY(do_literal(G1BarrierSetRuntime, clone)                      \
            do_literal(G1BarrierSetRuntime, write_ref_array_post_entry) \
            do_literal(G1BarrierSetRuntime, write_ref_array_pre_narrow_oop_entry) \
            do_literal(G1BarrierSetRuntime, write_ref_array_pre_oop_entry) \
            do_literal(G1BarrierSetRuntime, write_ref_field_pre_entry)  \
            )                                                           \
  do_literal(Interpreter, remove_activation_early_entry)                \
  do_literal(Interpreter, remove_activation_preserving_args_entry)      \
  do_literal(InterpreterRuntime, anewarray)                             \
  do_literal(InterpreterRuntime, at_safepoint)                          \
  do_literal(InterpreterRuntime, at_unwind)                             \
  do_literal(InterpreterRuntime, bcp_to_di)                             \
  do_literal(InterpreterRuntime, _breakpoint)                           \
  do_literal(InterpreterRuntime, build_method_counters)                 \
  do_literal(InterpreterRuntime, create_exception)                      \
  do_literal(InterpreterRuntime, create_klass_exception)                \
  do_literal(InterpreterRuntime, exception_handler_for_exception)       \
  do_literal(InterpreterRuntime, flat_array_load)                       \
  do_literal(InterpreterRuntime, flat_array_store)                      \
  do_literal(InterpreterRuntime, frequency_counter_overflow)            \
  do_literal(InterpreterRuntime, get_original_bytecode_at)              \
  do_literal(InterpreterRuntime, interpreter_contains)                  \
  do_literal(InterpreterRuntime, is_substitutable)                      \
  do_literal(InterpreterRuntime, ldc)                                   \
  do_literal(InterpreterRuntime, member_name_arg_or_null)               \
  do_literal(InterpreterRuntime, monitorenter)                          \
  do_literal(InterpreterRuntime, monitorexit)                           \
  do_literal(InterpreterRuntime, multianewarray)                        \
  do_literal(InterpreterRuntime, _new)                                  \
  do_literal(InterpreterRuntime, newarray)                              \
  do_literal(InterpreterRuntime, post_field_access)                     \
  do_literal(InterpreterRuntime, post_field_modification)               \
  do_literal(InterpreterRuntime, post_method_entry)                     \
  do_literal(InterpreterRuntime, post_method_exit)                      \
  do_literal(InterpreterRuntime, prepare_native_call)                   \
  do_literal(InterpreterRuntime, quicken_io_cc)                         \
  do_literal(InterpreterRuntime, read_flat_field)                       \
  do_literal(InterpreterRuntime, register_finalizer)                    \
  do_literal(InterpreterRuntime, resolve_from_cache)                    \
  do_literal(InterpreterRuntime, resolve_ldc)                           \
  do_literal(InterpreterRuntime, set_original_bytecode_at)              \
  do_literal(InterpreterRuntime, slow_signature_handler)                \
  do_literal(InterpreterRuntime, throw_AbstractMethodErrorWithMethod)   \
  do_literal(InterpreterRuntime, throw_AbstractMethodErrorVerbose)      \
  do_literal(InterpreterRuntime, throw_ArrayIndexOutOfBoundsException)  \
  do_literal(InterpreterRuntime, throw_ClassCastException)              \
  do_literal(InterpreterRuntime, throw_IncompatibleClassChangeErrorVerbose) \
  do_literal(InterpreterRuntime, throw_identity_exception) \
  do_literal(InterpreterRuntime, throw_illegal_monitor_state_exception) \
  do_literal(InterpreterRuntime, throw_pending_exception)               \
  do_literal(InterpreterRuntime, new_illegal_monitor_state_exception)   \
  do_literal(InterpreterRuntime, throw_StackOverflowError)              \
  do_literal(InterpreterRuntime, throw_delayed_StackOverflowError)      \
  do_literal(InterpreterRuntime, trace_bytecode)                        \
  do_literal(InterpreterRuntime, update_mdp_for_ret)                    \
  do_literal(InterpreterRuntime, write_flat_field)                      \
  do_literal(InterpreterRuntime, write_null_free_flat_field)            \
  NOT_PRODUCT(do_literal(InterpreterRuntime, verify_mdp))               \
  AARCH64_ONLY(NOT_ZERO(do_literal(JavaThread, aarch64_get_thread_helper))) \
  AARCH64_ONLY(do_literal(JavaThread, verify_cross_modify_fence_failure)) \
  JFR_ONLY(do_literal(JfrIntrinsicSupport, return_lease)                \
           do_literal(JfrIntrinsicSupport, write_checkpoint)            \
           )                                                            \
  do_literal(Klass, on_secondary_supers_verification_failure)           \
  do_literal(MacroAssembler, debug64)                                   \
  COMPILER2_ONLY(do_literal(OptoRuntime, compile_method_C)              \
                 do_literal(OptoRuntime, complete_monitor_locking_C)    \
                 do_literal(OptoRuntime, handle_exception_C)            \
                 do_literal(OptoRuntime, load_unknown_value_C)          \
                 do_literal(OptoRuntime, monitor_notifyAll_C)           \
                 do_literal(OptoRuntime, monitor_notify_C)              \
                 do_literal(OptoRuntime, multianewarray2_C)             \
                 do_literal(OptoRuntime, multianewarray3_C)             \
                 do_literal(OptoRuntime, multianewarray4_C)             \
                 do_literal(OptoRuntime, multianewarray5_C)             \
                 do_literal(OptoRuntime, multianewarrayN_C)             \
                 do_literal(OptoRuntime, new_array_C)                   \
                 do_literal(OptoRuntime, new_array_nozero_C)            \
                 do_literal(OptoRuntime, new_instance_C)                \
                 do_literal(OptoRuntime, register_finalizer_C)          \
                 do_literal(OptoRuntime, rethrow_C)                     \
                 do_literal(OptoRuntime, slow_arraycopy_C)              \
                 do_literal(OptoRuntime, store_unknown_value_C)         \
                 do_literal(OptoRuntime, vthread_end_first_transition_C) \
                 do_literal(OptoRuntime, vthread_end_transition_C)      \
                 do_literal(OptoRuntime, vthread_start_final_transition_C) \
                 do_literal(OptoRuntime, vthread_start_transition_C)    \
                 AMD64_ONLY(do_literal(C2_MacroAssembler, abort_verify_int_in_range) \
                            do_literal(C2_MacroAssembler, abort_verify_long_in_range) \
                            )                                           \
                 AARCH64_ONLY(do_literal(C2_MacroAssembler, abort_verify_int_in_range) \
                              do_literal(C2_MacroAssembler, abort_verify_long_in_range) \
                              )                                         \
                 )                                                      \
  NOT_PRODUCT(do_literal(os, breakpoint))                               \
  do_literal(os, elapsed_counter)                                       \
  do_literal(os, javaTimeMillis)                                        \
  do_literal(os, javaTimeNanos)                                         \
  X86_ONLY(NOT_ZERO(do_literal(Rdtsc, elapsed_counter)))                \
  COMPILER1_ONLY(do_literal(Runtime1, access_field_patching)            \
                 do_literal(Runtime1, buffer_value_args)                \
                 do_literal(Runtime1, buffer_value_args_no_receiver)    \
                 do_literal(Runtime1, check_abort_on_vm_exception)      \
                 do_literal(Runtime1, counter_overflow)                 \
                 do_literal(Runtime1, deoptimize)                       \
                 do_literal(Runtime1, exception_handler_for_pc)         \
                 do_literal(Runtime1, is_instance_of)                   \
                 do_literal(Runtime1, load_flat_array)                  \
                 do_literal(Runtime1, monitorenter)                     \
                 do_literal(Runtime1, monitorexit)                      \
                 do_literal(Runtime1, move_appendix_patching)           \
                 do_literal(Runtime1, move_klass_patching)              \
                 do_literal(Runtime1, move_mirror_patching)             \
                 do_literal(Runtime1, new_instance)                     \
                 do_literal(Runtime1, new_multi_array)                  \
                 do_literal(Runtime1, new_null_free_array)              \
                 do_literal(Runtime1, new_object_array)                 \
                 do_literal(Runtime1, new_type_array)                   \
                 do_literal(Runtime1, predicate_failed_trap)            \
                 do_literal(Runtime1, store_flat_array)                 \
                 do_literal(Runtime1, substitutability_check)           \
                 do_literal(Runtime1, throw_array_store_exception)      \
                 do_literal(Runtime1, throw_class_cast_exception)       \
                 do_literal(Runtime1, throw_div0_exception)             \
                 do_literal(Runtime1, throw_identity_exception)         \
                 do_literal(Runtime1, throw_illegal_monitor_state_exception) \
                 do_literal(Runtime1, throw_incompatible_class_change_error) \
                 do_literal(Runtime1, throw_index_exception)            \
                 do_literal(Runtime1, throw_null_pointer_exception)     \
                 do_literal(Runtime1, throw_range_check_exception)      \
                 do_literal(Runtime1, trace_block_entry)                \
                 do_literal(Runtime1, unimplemented_entry)              \
                 NOT_PRODUCT(do_literal(Runtime1, increment_throw_count)) \
                 )                                                      \
  do_literal(SafepointSynchronize, handle_polling_page_exception)       \
  do_literal(SharedRuntime, allocate_value_types)                       \
  do_literal(SharedRuntime, check_special_condition_for_native_trans)   \
  do_literal(SharedRuntime, complete_monitor_locking_C)                 \
  do_literal(SharedRuntime, complete_monitor_unlocking_C)               \
  do_literal(SharedRuntime, d2f)                                        \
  do_literal(SharedRuntime, d2i)                                        \
  do_literal(SharedRuntime, d2l)                                        \
  do_literal(SharedRuntime, dcos)                                       \
  do_literal(SharedRuntime, dexp)                                       \
  do_literal(SharedRuntime, dlog)                                       \
  do_literal(SharedRuntime, dlog10)                                     \
  do_literal(SharedRuntime, dpow)                                       \
  NOT_ZERO(do_literal(SharedRuntime, drem))                             \
  do_literal(SharedRuntime, dsin)                                       \
  do_literal(SharedRuntime, dtan)                                       \
  do_literal(SharedRuntime, dtrace_method_entry)                        \
  do_literal(SharedRuntime, dtrace_method_exit)                         \
  /* next one needs disambiguating */                                   \
  COMPILER1_ONLY(do_literal(SharedRuntime, dtrace_object_alloc_oop))    \
  do_literal(SharedRuntime, enable_stack_reserved_zone)                 \
  do_literal(SharedRuntime, exception_handler_for_return_address)       \
  do_literal(SharedRuntime, f2i)                                        \
  do_literal(SharedRuntime, f2l)                                        \
  do_literal(SharedRuntime, fixup_callers_callsite)                     \
  NOT_ZERO(do_literal(SharedRuntime, frem))                             \
  do_literal(SharedRuntime, handle_wrong_method)                        \
  do_literal(SharedRuntime, handle_wrong_method_abstract)               \
  do_literal(SharedRuntime, handle_wrong_method_ic_miss)                \
  do_literal(SharedRuntime, l2d)                                        \
  do_literal(SharedRuntime, l2f)                                        \
  do_literal(SharedRuntime, ldiv)                                       \
  do_literal(SharedRuntime, lmul)                                       \
  do_literal(SharedRuntime, lrem)                                       \
  AMD64_ONLY(NOT_ZERO(do_literal(SharedRuntime,montgomery_multiply)     \
                      do_literal(SharedRuntime, montgomery_square)      \
                      ))                                                \
  do_literal(SharedRuntime, OSR_migration_begin)                        \
  do_literal(SharedRuntime, OSR_migration_end)                          \
  do_literal(SharedRuntime, rc_trace_method_entry)                      \
  do_literal(SharedRuntime, register_finalizer)                         \
  do_literal(SharedRuntime, reguard_yellow_pages)                       \
  do_literal(SharedRuntime, resolve_opt_virtual_call_C)                 \
  do_literal(SharedRuntime, resolve_static_call_C)                      \
  do_literal(SharedRuntime, resolve_virtual_call_C)                     \
  do_literal(SharedRuntime, store_value_type_fields_to_buf)             \
  do_literal(SharedRuntime, throw_AbstractMethodError)                  \
  do_literal(SharedRuntime, throw_delayed_StackOverflowError)           \
  do_literal(SharedRuntime, throw_IncompatibleClassChangeError)         \
  do_literal(SharedRuntime, throw_NullPointerException_at_call)         \
  do_literal(SharedRuntime, throw_StackOverflowError)                   \
  SHENANDOAHGC_ONLY(do_literal(ShenandoahRuntime, arraycopy_barrier_narrow_oop) \
                    do_literal(ShenandoahRuntime, arraycopy_barrier_oop) \
                    do_literal(ShenandoahRuntime, clone)                \
                    do_literal(ShenandoahRuntime, load_reference_barrier_phantom) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_phantom_narrow) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_phantom_narrow_narrow) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_strong) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_strong_narrow) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_strong_narrow_narrow) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_weak) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_weak_narrow) \
                    do_literal(ShenandoahRuntime, load_reference_barrier_weak_narrow_narrow) \
                    do_literal(ShenandoahRuntime, write_barrier_pre)    \
                    do_literal(ShenandoahRuntime, write_barrier_pre_narrow) \
                    )                                                   \
  ZGC_ONLY(do_literal(ZBarrierSetRuntime, clone)                        \
           do_literal(ZBarrierSetRuntime, load_barrier_on_oop_array) \
           do_literal(ZBarrierSetRuntime, load_barrier_on_oop_field_preloaded) \
           do_literal(ZBarrierSetRuntime, load_barrier_on_oop_field_preloaded_store_good) \
           do_literal(ZBarrierSetRuntime, load_barrier_on_phantom_oop_field_preloaded) \
           do_literal(ZBarrierSetRuntime, load_barrier_on_weak_oop_field_preloaded) \
           do_literal(ZBarrierSetRuntime, no_keepalive_load_barrier_on_phantom_oop_field_preloaded) \
           do_literal(ZBarrierSetRuntime, no_keepalive_load_barrier_on_weak_oop_field_preloaded) \
           do_literal(ZBarrierSetRuntime, no_keepalive_store_barrier_on_oop_field_without_healing) \
           do_literal(ZBarrierSetRuntime, store_barrier_on_native_oop_field_without_healing) \
           do_literal(ZBarrierSetRuntime, store_barrier_on_oop_field_with_healing) \
           do_literal(ZBarrierSetRuntime, store_barrier_on_oop_field_without_healing) \
           do_literal( , ZPointerVectorLoadBadMask)                     \
           do_literal( , ZPointerVectorStoreBadMask)                    \
           do_literal( , ZPointerVectorStoreGoodMask)                   \
           )                                                            \
  do_literal(Thread, current)                                           \
  do_literal(UpcallLinker, handle_uncaught_exception)                   \
  do_literal(UpcallLinker, on_entry)                                    \
  do_literal(UpcallLinker, on_exit)                                     \
  /* need to insert this into a class scope */                          \
  NOT_PRODUCT(do_literal(, bad_compiled_vtable_index))                  \
                                                                        \
  /* computed addresses */                                              \
  AARCH64_ONLY(NOT_ZERO(do_computed(BarrierSetAssembler_patching_epoch_addr, \
                                    nullptr)))                          \
  RISCV64_ONLY(NOT_ZERO(do_computed(BarrierSetAssembler_patching_epoch_addr, \
                                    nullptr)))                          \
  do_computed(CompressedKlassPointers_base_addr,                        \
              nullptr)                                                  \
  do_computed(CompressedOops_base_addr,                                 \
              nullptr)                                                  \
  do_computed(Continuation_freeze_entry,                                \
              nullptr)                                                  \
  do_computed(Continuation_freeze_preempt_entry,                        \
              nullptr)                                                  \
  do_computed(Continuation_thaw_entry,                                  \
              nullptr)                                                  \
  do_computed(ContinuationEntry_thaw_call_pc_address,                   \
              nullptr)                                                  \
  JFR_ONLY(do_computed(JfrIntrinsicSupport_epoch_generation_address,    \
                       nullptr))                                        \
  do_computed(MountUnmountDisabler_global_vthread_transition_disable_count_address, \
              nullptr)                                                  \
  do_computed(MountUnmountDisabler_notify_jvmti_events_address,         \
              nullptr)                                                  \
  do_computed(ObjectMonitorTable_current_table_address,                 \
              nullptr)                                                  \
  COMPILER2_ONLY(do_computed(Parse_trap_stress_counter_address,         \
                             nullptr))                                  \
  NOT_PRODUCT(do_computed(SharedRuntime_nof_inlined_calls_addr,         \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_inlined_interface_calls_addr, \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_inlined_static_calls_addr,  \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_interface_calls_addr,       \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_megamorphic_calls_addr,     \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_normal_calls_addr,          \
                          nullptr)                                      \
              do_computed(SharedRuntime_nof_static_calls_addr,          \
                          nullptr)                                      \
              )                                                         \
  do_computed(StubRoutines_crc_table_addr,                              \
              nullptr)                                                  \
  do_computed(StubRoutines_verify_oop_count_addr,                       \
              nullptr)                                                  \
  do_computed(StubRoutines_verify_oop_subroutine_entry_address,         \
              nullptr)                                                  \
  do_computed(ThreadIdentifier_unsafe_offset,                           \
              nullptr)                                                  \
  /* n.b. card_table_base init depends on GC type */                    \
  CDS_ONLY(do_computed(AOTRuntimeConstants_card_table_base_address,     \
                       nullptr)  \
           do_computed(AOTRuntimeConstants_grain_shift_address,         \
                       AOTRuntimeConstants::grain_shift_address())      \
           do_computed(AOTRuntimeConstants_cset_base_address,           \
                       AOTRuntimeConstants::cset_base_address())        \
           do_computed(AOTRuntimeConstants_verify_oop_bits_address,     \
                       AOTRuntimeConstants::verify_oop_bits_address())  \
           do_computed(AOTRuntimeConstants_verify_oop_mask_address,     \
                       AOTRuntimeConstants::verify_oop_mask_address())  \
           )                                                            \

// helper macros to provide an AddressId enum tag from a declared
// literal or computed address address

#define LITERAL_ID(_class, _method)             \
  _class ## _ ## _method ## _id

#define COMPUTED_ID(_name, _init_default)       \
  _name ## _id

// helper macros to provide an AddressId enum tag from a declared
// literal or computed address address

#define LITERAL_NAME(_class, _method)           \
  # _class  "::" # _method

#define COMPUTED_NAME(_name, _init_default)     \
  # _name

// Helper macro to identify the target function for a declared literal
#define LITERAL_FN(_class, _method)     \
  CAST_FROM_FN_PTR(address, _class :: _method)


// Use the template macro to declare an enum that identifies all
// foreign literal and computed addresses

#define LITERAL_ID_DECLARATION(_class, _method) \
  LITERAL_ID(_class, _method) ,

#define COMPUTED_ID_DECLARATION(_name, _init_default)   \
  COMPUTED_ID(_name, _init_default)  ,

enum AddressId {
  NO_ADDRESSID = -1,
  ADDRESSES_DO(LITERAL_ID_DECLARATION, COMPUTED_ID_DECLARATION)
  NUM_ADDRESSIDS
};

#undef COMPUTED_ID_DECLARATION
#undef LITERAL_ID_DECLARATION

// init routine used to define all literal addresss and all computed
// addresss whose declared init_value expression does not evaluate to
// nullptr

extern void init_addresses();

// class used to manage address declarations
class AddressDeclarations
{
  friend class RuntimeAddress;
  friend class ExternalAddress;
  friend class Address;
private:
  enum AddressState {
    UNINIT = 0,
    LITERAL = 1,
    COMPUTED_UNINIT = 2,
    COMPUTED = 3,
  };
  static const char* state_name(AddressState state);
  struct AddressInfo {
    AddressState _state;
    address _value;
    AddressInfo() : _state(UNINIT) , _value(nullptr) { }
    bool inited() { return (_state == LITERAL || _state == COMPUTED); }
  };
  static AddressInfo _address_info[NUM_ADDRESSIDS];
  static AddressInfo* get_address_info(AddressId id);
  static address target(AddressId id);
public:
  static const char* address_name(AddressId id);
  static void init_addresses();
  static void add_literal(AddressId id, address value);
  static void add_computed(AddressId id, address init_value);
};

#endif // ADDRESS_DECLARATIONS_HPP
