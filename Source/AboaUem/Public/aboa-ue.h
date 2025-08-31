// Copyright © 2023 - 2025 Christopher Augustus
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

// NOTE: !!! std::any fails to cast across shared libraries on macOS
#define ABOA_UE_STD_ANY 1
#if ABOA_UE_STD_ANY
#include <any>
typedef std::any AboaUeDataAny;
#else
typedef void * AboaUeDataAny;
  // ^ TODO: @@@ placeholder for possible rewrite
#endif

#include <map>
#include <variant>

// !!! s7 types exposed, without definition, for now
struct  s7_cell;
struct  s7_scheme;
typedef s7_cell   * aboa_pointer;
typedef s7_scheme * aboa_session;
    // ^ we cannot use std::shared_ptr<...>
    //              or std::unique_ptr<...>
    // because struct s7_scheme is incomplete in s7.h

struct AboaUeCode {
  FString const path;
  FString const source;
};

enum struct AboaUeDataType {
  Nothing,
  ActorRef, Bool, Float, MapNameUptr, String,
  UobjectPtr, UobjectRef, Vector, VectorArray, VoidPtr
};

struct AboaUeDataRef {
  AboaUeDataAny   const any;
  AboaUeDataType  const type;
};

struct AboaUeDataArg {
  FString         const name;
  AboaUeDataRef   const ref;
};

typedef std::map<FString, AboaUeDataRef>
  AboaUeDataDict;

struct AboaUeState {
  FString const scmPath;
};

struct AboaUeMutant {
  AboaUeState   const state;
  aboa_session  const session;
};

auto bootAboaUe() -> AboaUeMutant;

auto loadAboaUeCode(
  FString const &path) -> AboaUeCode;

auto callAboaUeCode(
  AboaUeMutant    const & mutant,
  FString         const & callee = "",
  AboaUeDataDict  const & args = AboaUeDataDict()
) -> AboaUeDataDict;

auto runAboaUeCode(
  AboaUeMutant    const & mutant,
  AboaUeCode      const & code,
  FString         const & callee = "",
  AboaUeDataDict  const & args = AboaUeDataDict()
) -> AboaUeDataDict;

auto ABOAUEM_API
makeAboaUeDataDict(
  std::initializer_list<AboaUeDataArg> const &
) -> AboaUeDataDict;

auto ABOAUEM_API
makeAboaUeDataActorRef(AActor const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataFloat(float const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataMapNameUptr(TMap<FName,TObjectPtr<UObject>> const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataString(FString const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataUobjectPtr(UObject const *) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataUobjectRef(UObject const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataVector(FVector const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataVectorArray(TArray<FVector> const &) -> AboaUeDataRef;

auto ABOAUEM_API
makeAboaUeDataVoidPtr(void const *) -> AboaUeDataRef;

auto ABOAUEM_API
floatFromAboaUeDataDict(
  AboaUeDataDict  const & dict,
  FString         const & key
) -> float;

auto ABOAUEM_API
stringFromAboaUeDataDict(
  AboaUeDataDict  const & dict,
  FString         const & key
) -> FString;

auto ABOAUEM_API
vectorArrayFromAboaUeDataDict(
  AboaUeDataDict  const & dict,
  FString         const & key
) -> TArray<FVector>;

auto ABOAUEM_API
callLoadedAboaUeCode(
  FString         const & callee,
  AboaUeDataDict  const & args = AboaUeDataDict()
) -> AboaUeDataDict;

auto ABOAUEM_API
runCachedAboaUeCodeAtPath(
  FString         const & path,
  FString         const & callee,
  AboaUeDataDict  const & args = AboaUeDataDict(),
  bool                    forceReload = false
) -> AboaUeDataDict;
  // ^ caches and auto-loads observed file changes

// NEW API FOR CLIENTS TO DEFINE A PROC/FUNC

struct  aboa_pointer_error { aboa_pointer const pointer; };
struct  aboa_pointer_valid { aboa_pointer const pointer; };
typedef aboa_pointer (*aboaue_procedure)(aboa_session, aboa_pointer args);

auto ABOAUEM_API
aboaue_define_procedure(
  aboa_session  const session,
  aboaue_procedure    proc,
  const char *  const name,
  const char *  const doc,
  int                 argsreq,
  int                 argsopt,
  bool                argsrest
) -> aboa_pointer;

auto ABOAUEM_API
aboaue_apply_procedure(
  aboa_session  const session,
  aboa_pointer  const proc,
  aboa_pointer  const args
) -> void;

auto ABOAUEM_API
aboaue_arg_c_pointer_or_error(
  aboa_session const session,
  aboa_pointer const arg,
  int          const index,
  char const * const name
) -> std::variant<aboa_pointer_valid,aboa_pointer_error>;

auto ABOAUEM_API
aboaue_arg_hash_table_or_error(
  aboa_session  const session,
  aboa_pointer  const args,
  int           const index,
  char const *  const name
) -> std::variant<aboa_pointer,aboa_pointer_error>;

auto ABOAUEM_API
aboaue_arg_list_or_error(
  aboa_session  const session,
  aboa_pointer  const args,
  int           const index,
  char const *  const name
) -> std::variant<aboa_pointer,aboa_pointer_error>;

auto ABOAUEM_API
aboaue_arg_procedure_or_error(
  aboa_session  const session,
  aboa_pointer  const args,
  int           const index,
  char const *  const name
) -> std::variant<aboa_pointer_valid,aboa_pointer_error>;

auto ABOAUEM_API
aboaue_arg_string_or_error(
  aboa_session  const session,
  aboa_pointer  const args,
  int           const index,
  char const *  const name
) -> std::variant<char const *,aboa_pointer_error>;

template <class T>
auto ABOAUEM_API
aboaue_arg_typed_or_error(
  aboa_session  const session,
  aboa_pointer  const args,
  int           const index,
  char const *  const name
) -> std::variant<T const *,aboa_pointer_error>;

auto ABOAUEM_API
aboaue_string_map_from_hash_table(
  aboa_session  const session,
  aboa_pointer  const args
) -> TMap<FString,FString>;

auto ABOAUEM_API aboaue_list_empty(
  aboa_session) -> aboa_pointer;

auto ABOAUEM_API aboaue_list_prepend(
  aboa_session, aboa_pointer list, aboa_pointer value) -> aboa_pointer;

auto ABOAUEM_API aboaue_string_from_chars(
  aboa_session, const char *) -> aboa_pointer;

auto ABOAUEM_API aboaue_pointer_from_uobject(
  aboa_session, const UObject&) -> aboa_pointer;

auto ABOAUEM_API aboaue_result_false( aboa_session) -> aboa_pointer;
auto ABOAUEM_API aboaue_result_true(  aboa_session) -> aboa_pointer;
