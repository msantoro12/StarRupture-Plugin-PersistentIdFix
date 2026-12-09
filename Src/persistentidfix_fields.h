#pragma once

#include "plugin_interface.h"
#include "ChimeraMassCommon_classes.hpp"
#include "ChimeraMassCommon_structs.hpp"
#include "Chimera_structs.hpp"
#include "Chimera_classes.hpp"
#include "AuItems_structs.hpp"
#if defined(MODLOADER_CLIENT_BUILD)
#include "MassAIPrototypeEnemyRuntime_structs.hpp"
#endif
#include "plugin_map.h"

#include <cstdint>

// Every game value the plugin reads comes from the loader's version map (see
// plugin_map.h). All of them sit in one feature: a key the loader cannot resolve
// on the running game build is logged once and turns the fix off, and the
// plugin hooks nothing. Call DeclareFeatures before resolving any key.

#define PERSISTENTIDFIX_FIELD(Class, Member) SR_FIELD(decltype(SDK::Class::Member), Class, Member, 0)

namespace PersistentIdFields
{
    using PluginMap::KeysOf;

    // The persistent id subsystem's two maps and its id counter.
    inline auto IdHandleMap = PERSISTENTIDFIX_FIELD(UCrMassPersistentIDSubsystem, IDHandleMap);
    inline auto HandleIdMap = PERSISTENTIDFIX_FIELD(UCrMassPersistentIDSubsystem, HandleIDMap);
    inline auto MaxId       = PERSISTENTIDFIX_FIELD(UCrMassPersistentIDSubsystem, MaxID);

    // The high-water mark the game saved, and the save subsystem's retained copy of
    // the file it loaded (read when the map loads, before the sections are walked).
    inline auto SavedMaxId  = PERSISTENTIDFIX_FIELD(FCrMassSaveData, MaxPersistentID);
    inline auto LoadedSave  = PERSISTENTIDFIX_FIELD(UCrSaveSubsystem, SaveData);
    inline auto LoadedItemData = PERSISTENTIDFIX_FIELD(FCrSaveGameData, ItemData);

    // A persistent id is held by value, so its size is checked on the running build.
    inline auto PersistentIdSize  = SR_SIZE_CHECK(FCrMassPersistentEntityID);
    inline auto PersistentIdValue = PERSISTENTIDFIX_FIELD(FCrMassPersistentEntityID, ID);
    inline auto CachedHandle      = PERSISTENTIDFIX_FIELD(FCrMassPersistentEntityID, CachedHandle);

    // The save data the game's GetSaveData fills. The plugin reads them in place.
    namespace SaveRows
    {
        inline auto CustomNamesSize = SR_SIZE_CHECK(FBuildingCustomNameSaveData);
        inline auto CustomNames     = PERSISTENTIDFIX_FIELD(FBuildingCustomNameSaveData, CustomNames);

        inline auto AntennaSize = SR_SIZE_CHECK(FCrAntennaSaveData);
        inline auto Antennas    = PERSISTENTIDFIX_FIELD(FCrAntennaSaveData, Antennas);

        inline auto ZiplineReplicatorSize = SR_SIZE_CHECK(FCrZiplineReplicatorSaveData);
        inline auto ZiplinesActivity      = PERSISTENTIDFIX_FIELD(FCrZiplineReplicatorSaveData, ZiplinesActivity);

        inline auto ZiplineSize        = SR_SIZE_CHECK(FCrZiplineSaveData);
        inline auto ZiplineConnections = PERSISTENTIDFIX_FIELD(FCrZiplineSaveData, ZiplineConnections);

        inline auto BaseCoreReplicationSize = SR_SIZE_CHECK(FBaseCoreReplicationSaveData);
        inline auto AwaitingAttackTarget    = PERSISTENTIDFIX_FIELD(FBaseCoreReplicationSaveData, BaseCoreAwaitingForBaseAttackAfterUpgradeSaved);
        inline auto CurrentAttackTarget     = PERSISTENTIDFIX_FIELD(FBaseCoreReplicationSaveData, CurrentBaseCoreBaseAttackTargetSaved);
        inline auto BaseCores               = PERSISTENTIDFIX_FIELD(FBaseCoreReplicationSaveData, BaseCoreSaveData);

        inline auto BaseCoreSize = SR_SIZE_CHECK(FCrBaseCoreSaveData);
        inline auto BaseCore     = PERSISTENTIDFIX_FIELD(FCrBaseCoreSaveData, BaseCore);

        inline auto GameStateSize       = SR_SIZE_CHECK(FGameStateSaveData);
        inline auto AllCharactersBase   = PERSISTENTIDFIX_FIELD(FGameStateSaveData, AllCharactersBaseSaveData);
        inline auto DevicesCustomData   = PERSISTENTIDFIX_FIELD(FGameStateSaveData, DevicesCustomData);

        inline auto PlayersBaseSize = SR_SIZE_CHECK(FCrCharacterPlayersBaseSaveData);
        inline auto AllPlayers      = PERSISTENTIDFIX_FIELD(FCrCharacterPlayersBaseSaveData, AllPlayersSaveData);

        // The per-player entries are stepped through as map values at the size the
        // running game reflects, not at a compiled one.
        inline auto PlayerSize          = SR_SIZE(FCrCharacterPlayerBaseSaveDataPerPlayer);
        inline auto PlayerFloorId       = PERSISTENTIDFIX_FIELD(FCrCharacterPlayerBaseSaveDataPerPlayer, FloorPersistentEntityID);
        inline auto PlayerMapMenuState  = PERSISTENTIDFIX_FIELD(FCrCharacterPlayerBaseSaveDataPerPlayer, MapMenuState);
        inline auto PlayerGemsStore     = PERSISTENTIDFIX_FIELD(FCrCharacterPlayerBaseSaveDataPerPlayer, GemsStoreState);
        inline auto PlayerItemsStore    = PERSISTENTIDFIX_FIELD(FCrCharacterPlayerBaseSaveDataPerPlayer, ItemsStoreState);
        inline auto PlayerDiscovered    = PERSISTENTIDFIX_FIELD(FCrCharacterPlayerBaseSaveDataPerPlayer, DiscoveredBuildings);

        inline auto MapMenuStateSize     = SR_SIZE_CHECK(FCrPlayersMapMenuState);
        inline auto AntennasUncovered    = PERSISTENTIDFIX_FIELD(FCrPlayersMapMenuState, AntennasUncoveredFogOfWar);

        inline auto StoreStateSize       = SR_SIZE_CHECK(FAuItemsStoreComponentState);
        inline auto StoreItemInstances   = PERSISTENTIDFIX_FIELD(FAuItemsStoreComponentState, ItemsInstancesSaveData);
        inline auto StoreSlotedInstances = PERSISTENTIDFIX_FIELD(FAuItemsStoreComponentState, SlotedItemsInstancesSaveData);

#if defined(MODLOADER_CLIENT_BUILD)
        // Client-only sections of the save.
        inline auto SenderConnectionsSize = SR_SIZE_CHECK(FCrSenderConnectionsSaveData);
        inline auto SenderConnections     = PERSISTENTIDFIX_FIELD(FCrSenderConnectionsSaveData, SenderConnections);
        inline auto SenderReceiver        = PERSISTENTIDFIX_FIELD(FCrSenderConnectionData, Receiver);

        inline auto StorageSubsystemSize = SR_SIZE_CHECK(FCrStorageShareableSubsystemSaveData);
        inline auto StoragesData         = PERSISTENTIDFIX_FIELD(FCrStorageShareableSubsystemSaveData, StoragesData);
        inline auto StorageSize          = SR_SIZE_CHECK(FCrStorageShareableSaveData);
        inline auto StorageHandle        = PERSISTENTIDFIX_FIELD(FCrStorageShareableSaveData, StorageShareableHandlePersistent);

        inline auto SiteAttackSize     = SR_SIZE_CHECK(FBaseSiteAttackSubsystemSaveData);
        inline auto AttackedBaseCore   = PERSISTENTIDFIX_FIELD(FBaseSiteAttackSubsystemSaveData, AttackedBaseCoreHandlePersistent);
        inline auto InitialTarget      = PERSISTENTIDFIX_FIELD(FBaseSiteAttackSubsystemSaveData, InitialTargetEntity);
        inline auto SpawnerEntity      = PERSISTENTIDFIX_FIELD(FBaseSiteAttackSubsystemSaveData, SpawnerEntity);
#endif
    }

    // The Mass fragments the classifier reads in place through the compiled SDK types.
    // Each is held at its compiled size, so the running build must report the same.
    namespace ClassifierRows
    {
        inline auto AuAPMassFragmentSize = SR_SIZE_CHECK(FAuAPMassFragment);
        inline auto AuSplineConnectionFragmentSize = SR_SIZE_CHECK(FAuSplineConnectionFragment);
        inline auto CrAlienObeliskFragmentSize = SR_SIZE_CHECK(FCrAlienObeliskFragment);
        inline auto CrBuildingInfectionAlarmFragmentSize = SR_SIZE_CHECK(FCrBuildingInfectionAlarmFragment);
        inline auto CrBuildingInfectionFragmentSize = SR_SIZE_CHECK(FCrBuildingInfectionFragment);
        inline auto CrBuildingStateFragmentSize = SR_SIZE_CHECK(FCrBuildingStateFragment);
        inline auto CrCraftingFragmentSize = SR_SIZE_CHECK(FCrCraftingFragment);
        inline auto CrElectricityFragmentSize = SR_SIZE_CHECK(FCrElectricityFragment);
        inline auto CrEntitySaveDataSize = SR_SIZE_CHECK(FCrEntitySaveData);
        inline auto CrHeaterCoolerFragmentSize = SR_SIZE_CHECK(FCrHeaterCoolerFragment);
        inline auto CrInventoryFragmentSize = SR_SIZE_CHECK(FCrInventoryFragment);
        inline auto CrLogisticsAgentFragmentSize = SR_SIZE_CHECK(FCrLogisticsAgentFragment);
        inline auto CrLogisticsIntersectionFragmentSize = SR_SIZE_CHECK(FCrLogisticsIntersectionFragment);
        inline auto CrLogisticsLineFragmentSize = SR_SIZE_CHECK(FCrLogisticsLineFragment);
        inline auto CrLogisticsRequestContainerFragmentSize = SR_SIZE_CHECK(FCrLogisticsRequestContainerFragment);
        inline auto CrLogisticsRequestOptionsFragmentSize = SR_SIZE_CHECK(FCrLogisticsRequestOptionsFragment);
        inline auto CrLogisticsRoundaboutFragmentSize = SR_SIZE_CHECK(FCrLogisticsRoundaboutFragment);
        inline auto CrLogisticsSocketsFragmentSize = SR_SIZE_CHECK(FCrLogisticsSocketsFragment);
        inline auto CrLogisticsVerticalConnectorFragmentSize = SR_SIZE_CHECK(FCrLogisticsVerticalConnectorFragment);
        inline auto CrMassBuildingBaseCoreFragmentSize = SR_SIZE_CHECK(FCrMassBuildingBaseCoreFragment);
        inline auto CrMassBuildingStabilityDataSize = SR_SIZE_CHECK(FCrMassBuildingStabilityData);
        inline auto CrMassDynamicPillarFragmentSize = SR_SIZE_CHECK(FCrMassDynamicPillarFragment);
        inline auto CrMassEntityReplicationHelperSize = SR_SIZE_CHECK(FCrMassEntityReplicationHelper);
        inline auto CrMassFoundableFragmentSize = SR_SIZE_CHECK(FCrMassFoundableFragment);
        inline auto CrMassSaveDataSize = SR_SIZE_CHECK(FCrMassSaveData);
        inline auto CrMassTemperatureFragmentSize = SR_SIZE_CHECK(FCrMassTemperatureFragment);
        inline auto CrPackageReceiverFragmentSize = SR_SIZE_CHECK(FCrPackageReceiverFragment);
        inline auto CrStandaloneInfectionFragmentSize = SR_SIZE_CHECK(FCrStandaloneInfectionFragment);
        inline auto InstancedStructSize = SR_SIZE_CHECK(FInstancedStruct);
    }

    // Members of the Mass fragments the classifier reads. The ones it walks come out
    // of the fragment through these rows; the rest (client only) are layout the
    // fragment's size row stands for, held so a build that moved them turns the fix off.
    namespace FragmentRows
    {
        inline auto AgentCurrentPath = PERSISTENTIDFIX_FIELD(FCrLogisticsAgentFragment, CurrentPath);
        inline auto VerticalConnectorMoveSpeed = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnectorFragment, CachedMoveSpeedPerLine);
        inline auto ReplicationHelperEntity = PERSISTENTIDFIX_FIELD(FCrMassEntityReplicationHelper, Entity);

#if defined(MODLOADER_CLIENT_BUILD)
        inline auto VerticalConnectorLaneStates = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnectorFragment, LaneStates);
        inline auto VerticalConnectorFixedLength = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnectorFragment, FixedLength);
        inline auto LaneStateSize = SR_SIZE_CHECK(FCrLogisticsVerticalConnSimulationState);
        inline auto LaneStateOrderedItems = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnSimulationState, OrderedItems);
        inline auto LaneStateWaitingItem = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnSimulationState, WaitingItem);
        inline auto LaneStatePushOffState = PERSISTENTIDFIX_FIELD(FCrLogisticsVerticalConnSimulationState, PushOffState);
        inline auto RoundaboutItemSize = SR_SIZE_CHECK(FCrLogisticsRoundaboutItem);
        inline auto RoundaboutItemEnterTime = PERSISTENTIDFIX_FIELD(FCrLogisticsRoundaboutItem, EnterTime);
        inline auto LostDronePushOffSize = SR_SIZE_CHECK(FCrLostDronePushOffState);
        inline auto LostDroneTargetAgent = PERSISTENTIDFIX_FIELD(FCrLostDronePushOffState, TargetAgent);
        inline auto CraftingLastStartTime = PERSISTENTIDFIX_FIELD(FCrCraftingFragment, LastStartTime);
        inline auto IntersectionPushOffState = PERSISTENTIDFIX_FIELD(FCrLogisticsIntersectionFragment, PushOffState);
        inline auto LinePushOffState = PERSISTENTIDFIX_FIELD(FCrLogisticsLineFragment, PushOffState);
        inline auto RoundaboutPushOffState = PERSISTENTIDFIX_FIELD(FCrLogisticsRoundaboutFragment, PushOffState);
#endif
    }

    // Element structs the classifier reads member by member inside a size-checked parent.
    // Each is held at its compiled size too, so a build that resizes one turns the fix off.
    namespace NestedRows
    {
        inline auto BuildingSpawnPointsSaveDataSize = SR_SIZE_CHECK(FCrBuildingSpawnPointsSaveData);
        inline auto HeaterCoolerConnectionDataSize = SR_SIZE_CHECK(FCrHeaterCoolerConnectionData);
        inline auto LogisticsLineItemSize = SR_SIZE_CHECK(FCrLogisticsLineItem);
        inline auto LogisticsLineWaitingItemSize = SR_SIZE_CHECK(FCrLogisticsLineWaitingItem);
        inline auto LogisticsRoundaboutSimulationStateSize = SR_SIZE_CHECK(FCrLogisticsRoundaboutSimulationState);
        inline auto LogisticsSocketRuntimeDataSize = SR_SIZE_CHECK(FCrLogisticsSocketRuntimeData);
        inline auto MassEnviroWaveSubsystemStateSize = SR_SIZE_CHECK(FCrMassEnviroWaveSubsystemState);
        inline auto MassPersistentEntityIDArraySize = SR_SIZE_CHECK(FCrMassPersistentEntityIDArray);
        inline auto ThermalHeatModifiersSize = SR_SIZE_CHECK(FCrThermalHeatModifiers);
        inline auto LogisticsIntersectionMoveSpeedPerLineSize = SR_SIZE_CHECK(FCrLogisticsIntersectionMoveSpeedPerLine);
        inline auto LogisticsIntersectionSimulationStateSize = SR_SIZE_CHECK(FCrLogisticsIntersectionSimulationState);
        inline auto LogisticsLineSimulationStateSize = SR_SIZE_CHECK(FCrLogisticsLineSimulationState);
        inline auto LogisticsRequestSubsystemStateSize = SR_SIZE_CHECK(FCrLogisticsRequestSubsystemState);
        inline auto GenericMassGraphDataSize = SR_SIZE_CHECK(FCrGenericMassGraphData);
        inline auto LogisticsPathSegmentDataSize = SR_SIZE_CHECK(FCrLogisticsPathSegmentData);
        inline auto LogisticsRequestDataSize = SR_SIZE_CHECK(FCrLogisticsRequestData);
        inline auto LogisticsRequestRuntimeDataSize = SR_SIZE_CHECK(FCrLogisticsRequestRuntimeData);
        inline auto BuildingGraphDataSize = SR_SIZE_CHECK(FCrBuildingGraphData);
        inline auto LogisticsIntersectionItemSize = SR_SIZE_CHECK(FCrLogisticsIntersectionItem);
        inline auto BuildingStabilitySubsystemStateSize = SR_SIZE_CHECK(FCrBuildingStabilitySubsystemState);
    }

    // The fix as one feature: the four native functions and every row above.
    inline PluginMap::Feature Fix{ "persistentidfix", "Persistent id reuse",
        KeysOf("UCrSaveSubsystem::GetSaveData", "UCrSaveSubsystem::OnPreLoadMap",
            "UCrMassPersistentIDSubsystem::SetIDHandlePair", "UCrMassPersistentIDSubsystem::GetOrAddIDForHandle",
            IdHandleMap, HandleIdMap, MaxId, SavedMaxId, LoadedSave, LoadedItemData, PersistentIdSize, PersistentIdValue, CachedHandle,
            SaveRows::CustomNamesSize, SaveRows::CustomNames, SaveRows::AntennaSize, SaveRows::Antennas,
            SaveRows::ZiplineReplicatorSize, SaveRows::ZiplinesActivity,
            SaveRows::ZiplineSize, SaveRows::ZiplineConnections,
            SaveRows::BaseCoreReplicationSize, SaveRows::AwaitingAttackTarget, SaveRows::CurrentAttackTarget,
            SaveRows::BaseCores, SaveRows::BaseCoreSize, SaveRows::BaseCore,
            SaveRows::GameStateSize, SaveRows::AllCharactersBase, SaveRows::DevicesCustomData,
            SaveRows::PlayersBaseSize, SaveRows::AllPlayers,
            SaveRows::PlayerSize, SaveRows::PlayerFloorId, SaveRows::PlayerMapMenuState,
            SaveRows::PlayerGemsStore, SaveRows::PlayerItemsStore, SaveRows::PlayerDiscovered,
            ClassifierRows::AuAPMassFragmentSize,
            ClassifierRows::AuSplineConnectionFragmentSize,
            ClassifierRows::CrAlienObeliskFragmentSize,
            ClassifierRows::CrBuildingInfectionAlarmFragmentSize,
            ClassifierRows::CrBuildingInfectionFragmentSize,
            ClassifierRows::CrBuildingStateFragmentSize,
            ClassifierRows::CrCraftingFragmentSize,
            ClassifierRows::CrElectricityFragmentSize,
            ClassifierRows::CrEntitySaveDataSize,
            ClassifierRows::CrHeaterCoolerFragmentSize,
            ClassifierRows::CrInventoryFragmentSize,
            ClassifierRows::CrLogisticsAgentFragmentSize,
            ClassifierRows::CrLogisticsIntersectionFragmentSize,
            ClassifierRows::CrLogisticsLineFragmentSize,
            ClassifierRows::CrLogisticsRequestContainerFragmentSize,
            ClassifierRows::CrLogisticsRequestOptionsFragmentSize,
            ClassifierRows::CrLogisticsRoundaboutFragmentSize,
            ClassifierRows::CrLogisticsSocketsFragmentSize,
            ClassifierRows::CrLogisticsVerticalConnectorFragmentSize,
            ClassifierRows::CrMassBuildingBaseCoreFragmentSize,
            ClassifierRows::CrMassBuildingStabilityDataSize,
            ClassifierRows::CrMassDynamicPillarFragmentSize,
            ClassifierRows::CrMassEntityReplicationHelperSize,
            ClassifierRows::CrMassFoundableFragmentSize,
            ClassifierRows::CrMassSaveDataSize,
            ClassifierRows::CrMassTemperatureFragmentSize,
            ClassifierRows::CrPackageReceiverFragmentSize,
            ClassifierRows::CrStandaloneInfectionFragmentSize,
            ClassifierRows::InstancedStructSize,
            NestedRows::BuildingSpawnPointsSaveDataSize,
            NestedRows::HeaterCoolerConnectionDataSize,
            NestedRows::LogisticsLineItemSize,
            NestedRows::LogisticsLineWaitingItemSize,
            NestedRows::LogisticsRoundaboutSimulationStateSize,
            NestedRows::LogisticsSocketRuntimeDataSize,
            NestedRows::MassEnviroWaveSubsystemStateSize,
            NestedRows::MassPersistentEntityIDArraySize,
            NestedRows::ThermalHeatModifiersSize,
            NestedRows::LogisticsIntersectionMoveSpeedPerLineSize,
            NestedRows::LogisticsIntersectionSimulationStateSize,
            NestedRows::LogisticsLineSimulationStateSize,
            NestedRows::LogisticsRequestSubsystemStateSize,
            NestedRows::GenericMassGraphDataSize,
            NestedRows::LogisticsPathSegmentDataSize,
            NestedRows::LogisticsRequestDataSize,
            NestedRows::LogisticsRequestRuntimeDataSize,
            NestedRows::BuildingGraphDataSize,
            NestedRows::LogisticsIntersectionItemSize,
            NestedRows::BuildingStabilitySubsystemStateSize,
            SaveRows::MapMenuStateSize, SaveRows::AntennasUncovered,
            SaveRows::StoreStateSize, SaveRows::StoreItemInstances, SaveRows::StoreSlotedInstances,
            FragmentRows::AgentCurrentPath, FragmentRows::VerticalConnectorMoveSpeed, FragmentRows::ReplicationHelperEntity
#if defined(MODLOADER_CLIENT_BUILD)
            , FragmentRows::VerticalConnectorLaneStates, FragmentRows::VerticalConnectorFixedLength,
            FragmentRows::LaneStateSize, FragmentRows::LaneStateOrderedItems, FragmentRows::LaneStateWaitingItem,
            FragmentRows::LaneStatePushOffState, FragmentRows::RoundaboutItemSize, FragmentRows::RoundaboutItemEnterTime,
            FragmentRows::LostDronePushOffSize, FragmentRows::LostDroneTargetAgent, FragmentRows::CraftingLastStartTime,
            FragmentRows::IntersectionPushOffState, FragmentRows::LinePushOffState, FragmentRows::RoundaboutPushOffState,
            SaveRows::SenderConnectionsSize, SaveRows::SenderConnections, SaveRows::SenderReceiver,
            SaveRows::StorageSubsystemSize, SaveRows::StoragesData, SaveRows::StorageSize, SaveRows::StorageHandle,
            SaveRows::SiteAttackSize, SaveRows::AttackedBaseCore, SaveRows::InitialTarget, SaveRows::SpawnerEntity
#endif
            ), {} };

    // Asks the loader for every row. Each is asked even after a miss, so the log
    // lists them all. False when any did not resolve; the loader has then turned
    // the feature off.
    inline bool Resolve(IPluginSelf* self, IPluginHookScanner* scanner)
    {
        bool all = PluginMap::ResolveFields(scanner, self,
            IdHandleMap, HandleIdMap, MaxId, SavedMaxId, LoadedSave, LoadedItemData, PersistentIdSize, PersistentIdValue, CachedHandle,
            SaveRows::CustomNamesSize, SaveRows::CustomNames, SaveRows::AntennaSize, SaveRows::Antennas,
            SaveRows::ZiplineReplicatorSize, SaveRows::ZiplinesActivity,
            SaveRows::ZiplineSize, SaveRows::ZiplineConnections,
            SaveRows::BaseCoreReplicationSize, SaveRows::AwaitingAttackTarget, SaveRows::CurrentAttackTarget,
            SaveRows::BaseCores, SaveRows::BaseCoreSize, SaveRows::BaseCore,
            SaveRows::GameStateSize, SaveRows::AllCharactersBase, SaveRows::DevicesCustomData,
            SaveRows::PlayersBaseSize, SaveRows::AllPlayers,
            SaveRows::PlayerSize, SaveRows::PlayerFloorId, SaveRows::PlayerMapMenuState,
            SaveRows::PlayerGemsStore, SaveRows::PlayerItemsStore, SaveRows::PlayerDiscovered,
            ClassifierRows::AuAPMassFragmentSize,
            ClassifierRows::AuSplineConnectionFragmentSize,
            ClassifierRows::CrAlienObeliskFragmentSize,
            ClassifierRows::CrBuildingInfectionAlarmFragmentSize,
            ClassifierRows::CrBuildingInfectionFragmentSize,
            ClassifierRows::CrBuildingStateFragmentSize,
            ClassifierRows::CrCraftingFragmentSize,
            ClassifierRows::CrElectricityFragmentSize,
            ClassifierRows::CrEntitySaveDataSize,
            ClassifierRows::CrHeaterCoolerFragmentSize,
            ClassifierRows::CrInventoryFragmentSize,
            ClassifierRows::CrLogisticsAgentFragmentSize,
            ClassifierRows::CrLogisticsIntersectionFragmentSize,
            ClassifierRows::CrLogisticsLineFragmentSize,
            ClassifierRows::CrLogisticsRequestContainerFragmentSize,
            ClassifierRows::CrLogisticsRequestOptionsFragmentSize,
            ClassifierRows::CrLogisticsRoundaboutFragmentSize,
            ClassifierRows::CrLogisticsSocketsFragmentSize,
            ClassifierRows::CrLogisticsVerticalConnectorFragmentSize,
            ClassifierRows::CrMassBuildingBaseCoreFragmentSize,
            ClassifierRows::CrMassBuildingStabilityDataSize,
            ClassifierRows::CrMassDynamicPillarFragmentSize,
            ClassifierRows::CrMassEntityReplicationHelperSize,
            ClassifierRows::CrMassFoundableFragmentSize,
            ClassifierRows::CrMassSaveDataSize,
            ClassifierRows::CrMassTemperatureFragmentSize,
            ClassifierRows::CrPackageReceiverFragmentSize,
            ClassifierRows::CrStandaloneInfectionFragmentSize,
            ClassifierRows::InstancedStructSize,
            NestedRows::BuildingSpawnPointsSaveDataSize,
            NestedRows::HeaterCoolerConnectionDataSize,
            NestedRows::LogisticsLineItemSize,
            NestedRows::LogisticsLineWaitingItemSize,
            NestedRows::LogisticsRoundaboutSimulationStateSize,
            NestedRows::LogisticsSocketRuntimeDataSize,
            NestedRows::MassEnviroWaveSubsystemStateSize,
            NestedRows::MassPersistentEntityIDArraySize,
            NestedRows::ThermalHeatModifiersSize,
            NestedRows::LogisticsIntersectionMoveSpeedPerLineSize,
            NestedRows::LogisticsIntersectionSimulationStateSize,
            NestedRows::LogisticsLineSimulationStateSize,
            NestedRows::LogisticsRequestSubsystemStateSize,
            NestedRows::GenericMassGraphDataSize,
            NestedRows::LogisticsPathSegmentDataSize,
            NestedRows::LogisticsRequestDataSize,
            NestedRows::LogisticsRequestRuntimeDataSize,
            NestedRows::BuildingGraphDataSize,
            NestedRows::LogisticsIntersectionItemSize,
            NestedRows::BuildingStabilitySubsystemStateSize,
            SaveRows::MapMenuStateSize, SaveRows::AntennasUncovered,
            SaveRows::StoreStateSize, SaveRows::StoreItemInstances, SaveRows::StoreSlotedInstances,
            FragmentRows::AgentCurrentPath, FragmentRows::VerticalConnectorMoveSpeed, FragmentRows::ReplicationHelperEntity);
#if defined(MODLOADER_CLIENT_BUILD)
        all = PluginMap::ResolveFields(scanner, self,
            FragmentRows::VerticalConnectorLaneStates, FragmentRows::VerticalConnectorFixedLength,
            FragmentRows::LaneStateSize, FragmentRows::LaneStateOrderedItems, FragmentRows::LaneStateWaitingItem,
            FragmentRows::LaneStatePushOffState, FragmentRows::RoundaboutItemSize, FragmentRows::RoundaboutItemEnterTime,
            FragmentRows::LostDronePushOffSize, FragmentRows::LostDroneTargetAgent, FragmentRows::CraftingLastStartTime,
            FragmentRows::IntersectionPushOffState, FragmentRows::LinePushOffState, FragmentRows::RoundaboutPushOffState,
            SaveRows::SenderConnectionsSize, SaveRows::SenderConnections, SaveRows::SenderReceiver,
            SaveRows::StorageSubsystemSize, SaveRows::StoragesData, SaveRows::StorageSize, SaveRows::StorageHandle,
            SaveRows::SiteAttackSize, SaveRows::AttackedBaseCore, SaveRows::InitialTarget, SaveRows::SpawnerEntity) && all;
#endif
        return all;
    }

    // The member of `object`, or an empty value when the row did not resolve
    // (the feature is then off and nothing reads it).
    template <class T, class Object>
    const T& Read(const PluginField<T>& field, const Object* object)
    {
        static const T empty{};
        const T* at = field.In(static_cast<const void*>(object));
        return at ? *at : empty;
    }

    // A persistent id's number.
    inline uint32_t IdOf(const SDK::FCrMassPersistentEntityID& id)
    {
        return PluginMap::ValueOr(PersistentIdValue, &id, uint32_t{ 0 });
    }

    inline void SetId(SDK::FCrMassPersistentEntityID& id, uint32_t value, SDK::FMassEntityHandle handle)
    {
        if (auto* at = PersistentIdValue.In(static_cast<void*>(&id)))
            *at = value;
        if (auto* at = CachedHandle.In(static_cast<void*>(&id)))
            *at = handle;
    }

    // Only the id number, for a return value the game fills in.
    inline void SetIdNumber(SDK::FCrMassPersistentEntityID& id, uint32_t value)
    {
        if (auto* at = PersistentIdValue.In(static_cast<void*>(&id)))
            *at = value;
    }

    inline const SDK::FMassEntityHandle& CachedHandleOf(const SDK::FCrMassPersistentEntityID& id)
    {
        return Read(CachedHandle, &id);
    }

    // The subsystem's id counter.
    inline uint32_t MaxIdOf(const SDK::UCrMassPersistentIDSubsystem* subsystem)
    {
        return PluginMap::ValueOr(MaxId, subsystem, uint32_t{ 0 });
    }

    inline void IncrementMaxId(SDK::UCrMassPersistentIDSubsystem* subsystem)
    {
        if (auto* at = MaxId.In(static_cast<void*>(subsystem)))
            ++*at;
    }

    inline const auto& IdHandleMapOf(const SDK::UCrMassPersistentIDSubsystem* subsystem)
    {
        return Read(IdHandleMap, subsystem);
    }

    inline const auto& HandleIdMapOf(const SDK::UCrMassPersistentIDSubsystem* subsystem)
    {
        return Read(HandleIdMap, subsystem);
    }
}
