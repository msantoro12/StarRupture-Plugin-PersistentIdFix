#pragma once

#include "plugin_interface.h"
#include "plugin_map.h"
#include "ChimeraMassCommon_classes.hpp"
#include "ChimeraMassCommon_structs.hpp"
#include "Chimera_structs.hpp"
#include "Chimera_classes.hpp"
#include "AuItems_structs.hpp"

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

    // The fix as one feature: the four native functions and every row above.
    inline PluginMap::Feature Fix{ "persistentidfix", "Persistent id reuse",
        KeysOf("UCrSaveSubsystem::GetSaveData", "UCrSaveSubsystem::OnPreLoadMap",
            "UCrMassPersistentIDSubsystem::SetIDHandlePair", "UCrMassPersistentIDSubsystem::GetOrAddIDForHandle",
            IdHandleMap, HandleIdMap, MaxId, PersistentIdSize, PersistentIdValue, CachedHandle,
            SaveRows::CustomNamesSize, SaveRows::CustomNames, SaveRows::AntennaSize, SaveRows::Antennas,
            SaveRows::ZiplineReplicatorSize, SaveRows::ZiplinesActivity,
            SaveRows::ZiplineSize, SaveRows::ZiplineConnections,
            SaveRows::BaseCoreReplicationSize, SaveRows::AwaitingAttackTarget, SaveRows::CurrentAttackTarget,
            SaveRows::BaseCores, SaveRows::BaseCoreSize, SaveRows::BaseCore,
            SaveRows::GameStateSize, SaveRows::AllCharactersBase, SaveRows::DevicesCustomData,
            SaveRows::PlayersBaseSize, SaveRows::AllPlayers,
            SaveRows::PlayerSize, SaveRows::PlayerFloorId, SaveRows::PlayerMapMenuState,
            SaveRows::PlayerGemsStore, SaveRows::PlayerItemsStore, SaveRows::PlayerDiscovered,
            SaveRows::MapMenuStateSize, SaveRows::AntennasUncovered,
            SaveRows::StoreStateSize, SaveRows::StoreItemInstances, SaveRows::StoreSlotedInstances
#if defined(MODLOADER_CLIENT_BUILD)
            , SaveRows::SenderConnectionsSize, SaveRows::SenderConnections,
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
            IdHandleMap, HandleIdMap, MaxId, PersistentIdSize, PersistentIdValue, CachedHandle,
            SaveRows::CustomNamesSize, SaveRows::CustomNames, SaveRows::AntennaSize, SaveRows::Antennas,
            SaveRows::ZiplineReplicatorSize, SaveRows::ZiplinesActivity,
            SaveRows::ZiplineSize, SaveRows::ZiplineConnections,
            SaveRows::BaseCoreReplicationSize, SaveRows::AwaitingAttackTarget, SaveRows::CurrentAttackTarget,
            SaveRows::BaseCores, SaveRows::BaseCoreSize, SaveRows::BaseCore,
            SaveRows::GameStateSize, SaveRows::AllCharactersBase, SaveRows::DevicesCustomData,
            SaveRows::PlayersBaseSize, SaveRows::AllPlayers,
            SaveRows::PlayerSize, SaveRows::PlayerFloorId, SaveRows::PlayerMapMenuState,
            SaveRows::PlayerGemsStore, SaveRows::PlayerItemsStore, SaveRows::PlayerDiscovered,
            SaveRows::MapMenuStateSize, SaveRows::AntennasUncovered,
            SaveRows::StoreStateSize, SaveRows::StoreItemInstances, SaveRows::StoreSlotedInstances);
#if defined(MODLOADER_CLIENT_BUILD)
        all = PluginMap::ResolveFields(scanner, self,
            SaveRows::SenderConnectionsSize, SaveRows::SenderConnections,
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
