// Copyright © 2023 - 2025 Christopher Augustus
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "AboaUem.h"

IMPLEMENT_MODULE(FAboaUem, AboaUem)

void FAboaUem::StartupModule() {
  _sessionMutant = std::make_unique<AboaUeMutant>(
    bootAboaUe());
}

void FAboaUem::ShutdownModule() {
  if (_sessionMutant->s7session)
    s7_free(_sessionMutant->s7session);
}

auto FAboaUem::callCode( // declaration in aboa-ue.h
  FString         const & callee,
  AboaUeDataDict  const & args
) -> AboaUeDataDict {
  return callAboaUeCode(*_sessionMutant, callee, args);
}

auto FAboaUem::runCodeAtPath(
  FString         const & path,
  FString         const & callee,
  AboaUeDataDict  const & args,
  bool                    forceReload
) -> AboaUeDataDict {
  auto codeiter = _codeCacheMutant.find(path);
  if (codeiter == _codeCacheMutant.end() || forceReload) {
    auto code = loadAboaUeCode(path);
    if (codeiter != _codeCacheMutant.end())
      _codeCacheMutant.erase(codeiter);
    _codeCacheMutant.emplace(
      std::make_pair(path, code)); // TODO: $$$ OPTIMIZE COPIES
    return runAboaUeCode(*_sessionMutant, code, callee, args);
  } else
    return runAboaUeCode(*_sessionMutant, codeiter->second, callee, args);
}

static
auto accessAboaUemMutant() -> FAboaUem * {
  return FModuleManager::Get().GetModulePtr<FAboaUem>("AboaUem");
}

auto callLoadedAboaUeCode( // declaration in aboa-ue.h
  FString         const & callee,
  AboaUeDataDict  const & args
) -> AboaUeDataDict {
  auto uem = accessAboaUemMutant();
  return uem ? uem->callCode(callee, args)
             : // TODO: TEXT("## Failed to access AboaUem");
               AboaUeDataDict();
}

auto runCachedAboaUeCodeAtPath( // declaration in aboa-ue.h
  FString         const & path,
  FString         const & callee,
  AboaUeDataDict  const & args,
  bool                    forceReload
) -> AboaUeDataDict {
  auto uem = accessAboaUemMutant();
  return uem ? uem->runCodeAtPath(path, callee, args, forceReload)
             : // TODO: TEXT("## Failed to access AboaUem");
               AboaUeDataDict();
}
