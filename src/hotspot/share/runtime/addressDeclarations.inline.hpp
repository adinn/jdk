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
#ifndef ADDRESS_DECLARATIONS_INLINE_HPP
#define ADDRESS_DECLARATIONS_INLINE_HPP
// this file needs to include all headers that declare: either a
// literal address target; or a method that are invoked to retreive a
// computed address target.

#include "code/aotCodeCache.hpp"
#include "gc/shared/barrierSetAssembler.hpp"
#include "gc/shared/barrierSetNMethod.hpp"
#include "interpreter/interpreterRuntime.hpp"
#include "prims/downcallLinker.hpp"
#include "prims/upcallLinker.hpp"
#include "runtime/continuation.hpp"
#ifndef PRODUCT
#include "code/vtableStubs.hpp"
#endif

#ifdef COMPILER1
#include "c1/c1_Runtime1.hpp"
#if INCLUDE_G1GC
#include "gc/g1/c1/g1BarrierSetC1.hpp"
#include "gc/shared/c1/barrierSetC1.hpp"
#endif
#if INCLUDE_SHENANDOAHGC
#include "gc/shenandoah/c1/shenandoahBarrierSetC1.hpp"
#endif // INCLUDE_SHENANDOAHGC
#include "gc/z/c1/zBarrierSetC1.hpp"
#endif // COMPILER1
#ifdef COMPILER2
#include "opto/c2_MacroAssembler.hpp"
#include "opto/parse.hpp"
#include "opto/runtime.hpp"
#endif
#if INCLUDE_JFR
#include "jfr/support/jfrIntrinsics.hpp"
#endif
#if INCLUDE_G1GC
#include "gc/g1/g1BarrierSetRuntime.hpp"
#include "gc/g1/g1HeapRegion.hpp"
#endif
#if INCLUDE_SHENANDOAHGC
#include "gc/shenandoah/shenandoahHeapRegion.hpp"
#include "gc/shenandoah/shenandoahRuntime.hpp"
#endif
#if INCLUDE_ZGC
#include "gc/z/zBarrierSetRuntime.hpp"
#endif
#if defined(X86) && !defined(ZERO)
#include "rdtsc_x86.hpp"
#endif

#endif // ADDRESS_DECLARATIONS_INLINE_HPP
