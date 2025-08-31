// Copyright © 2025 Christopher Augustus
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "AboaActorComponent.h"

#include "EngineMinimal.h"

#include "aboa-ue.h"
#include "aboa-ue-helper.h"

static auto pluginSourcePath(
  FString const & dirPlugin,
  FString const & dirSource,
  FString const & filename
) -> FString {
  return PluginFilePath(dirPlugin, dirSource, filename);
}

UAboaActorComponent::UAboaActorComponent(
  const FObjectInitializer& ObjectInitializer
) : Super(ObjectInitializer)
{
  // contrary with super defaults
  bWantsInitializeComponent                   = true;
  PrimaryComponentTick.bCanEverTick           = true;
  PrimaryComponentTick.bStartWithTickEnabled  = false;
}

// virtual
UAboaActorComponent::~UAboaActorComponent()
{}

// virtual
void UAboaActorComponent::InitializeComponent() {
  Super::InitializeComponent();
  if (GetOwner()->IsHidden())
    return;
  auto results = runCachedAboaUeCodeAtPath(
    pluginSourcePath(AboaDirPlugin, AboaDirSource, AboaFilename),
    "a-" + AboaNamespace + "-init",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())}}),
    true); // forceReload TODO: ### UNTIL AUTO-RELOAD IS IMPLEMENTED
  //PrintStringToScreen(dumpAboaUeDataDict(results));
    // ^ TODO: ### TRACING
  //PrintStringToScreen(stringFromAboaUeDataDict(results, "result"));
    // ^ TODO: ### TRACING
}

// virtual
void UAboaActorComponent::BeginPlay() {
  Super::BeginPlay();
  if (GetOwner()->IsHidden())
    return;
  auto results = callLoadedAboaUeCode(
    "a-" + AboaNamespace + "-begin-play",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())}}));
}

// virtual
void UAboaActorComponent::EndPlay(
  const EEndPlayReason::Type EndPlayReason
) {
  Super::EndPlay(EndPlayReason);
  if (GetOwner()->IsHidden())
    return;
  auto results = callLoadedAboaUeCode(
    "a-" + AboaNamespace + "-end-play",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())}}));
}

// virtual
void UAboaActorComponent::TickComponent(
  float                         DeltaTime,
  enum ELevelTick               TickType,
  FActorComponentTickFunction * ThisTickFunction
) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
  if (GetOwner()->IsHidden())
    return;
  auto results = callLoadedAboaUeCode(
    "a-" + AboaNamespace + "-tick",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())},
      {"delta", makeAboaUeDataFloat(DeltaTime)}}));
}

// virtual
void UAboaActorComponent::UninitializeComponent() {
  Super::UninitializeComponent();
  if (GetOwner()->IsHidden())
    return;
  auto results = callLoadedAboaUeCode(
    "a-" + AboaNamespace + "-uninit",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())}}));
}

// virtual
void UAboaActorComponent::ReadState(const State& state) {
  auto results = callLoadedAboaUeCode(
    "a-" + AboaNamespace + "-read-state",
    makeAboaUeDataDict({
      {"actor", makeAboaUeDataActorRef(*GetOwner())},
      {"state", makeAboaUeDataVoidPtr(&state)}}));
}
