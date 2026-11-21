#pragma once

// CS2 Memory Patterns for Signature Scanning
// Generated from: https://github.com/a2x/cs2-dumper
// Last Updated: 2026-11-21
//
// These patterns are used to dynamically find offsets when they change after game updates.
// Patterns are byte sequences with wildcards (?) for variable bytes.
//
// Format: "AA BB ? ? CC DD" where ? represents wildcard bytes

#include <string>
#include <cstdint>

namespace CS2Patterns {
    // client.dll patterns
    namespace ClientDll {
        // EntityList / GameEntitySystem pattern (riprel, offset 3)
        constexpr const char* dwEntityList = "48 8B 1D ? ? ? ? 48 89 1D ? ? ? ?";

        // LocalPlayerController pattern (riprel, offset 3)
        constexpr const char* dwLocalPlayerController = "48 8B 05 ? ? ? ? 41 89 BE";

        // LocalPlayerPawn pattern (riprel, offset 3)
        // Note: dwLocalPlayerPawn resolved via pPrediction RVA 0x25579C0
        constexpr const char* dwLocalPlayerPawn = "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 40 53 56 41 54";

        // ViewMatrix (pWorldToProjectionMatrix) pattern (riprel, offset 3)
        constexpr const char* dwViewMatrix = "48 8D 0D ? ? ? ? 48 C1 E0 06";

        // GameRules pattern (riprel, offset 3)
        constexpr const char* dwGameRules = "48 8B 1D ? ? ? ? 48 8D 54 24 ? 0F 28 D0 48 8D 4C 24 ?";

        // PlantedC4 pattern (riprel, offset 3)
        constexpr const char* dwPlantedC4 = "48 39 2D ? ? ? ? 75 ? 49 89 AE";

        // GlobalVars pattern (riprel, offset 3)
        constexpr const char* dwGlobalVars = "48 89 15 ? ? ? ? 48 89 42";

        // ViewAngles — accessed via CSGOInput instance
        // Use pCSGOInputInstance pattern (riprel, offset 3)
        constexpr const char* dwCSGOInput = "48 89 05 ? ? ? ? 0F 57 C0 0F 11 05";

        // GlowManager pattern (riprel, offset 3)
        constexpr const char* dwGlowManager = "48 8B 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 8B 41";

        // EntitySystem pattern (riprel, offset 3)
        constexpr const char* dwEntitySystem = "48 8B 0D ? ? ? ? 48 89 7C 24 60 8B FB";
    }

    // Pattern scanning helper structure
    struct Pattern {
        const char* name;
        const char* module;
        const char* pattern;
        std::ptrdiff_t offset;
        bool isRelative;
        int relativeOffset;
    };

    // Predefined patterns for scanning
    constexpr Pattern PATTERNS[] = {
        {"dwEntityList",            "client.dll", ClientDll::dwEntityList,            0, true, 3},
        {"dwLocalPlayerController", "client.dll", ClientDll::dwLocalPlayerController, 0, true, 3},
        {"dwLocalPlayerPawn",       "client.dll", ClientDll::dwLocalPlayerPawn,       0, true, 3},
        {"dwViewMatrix",            "client.dll", ClientDll::dwViewMatrix,            0, true, 3},
        {"dwGameRules",             "client.dll", ClientDll::dwGameRules,             0, true, 3},
        {"dwPlantedC4",             "client.dll", ClientDll::dwPlantedC4,             0, true, 3},
        {"dwGlobalVars",            "client.dll", ClientDll::dwGlobalVars,            0, true, 3},
        {"dwCSGOInput",             "client.dll", ClientDll::dwCSGOInput,             0, true, 3},
        {"dwGlowManager",           "client.dll", ClientDll::dwGlowManager,           0, true, 3},
        {"dwEntitySystem",          "client.dll", ClientDll::dwEntitySystem,          0, true, 3},
    };
}

// Helper function declarations for pattern scanning
namespace PatternScanner {
    /**
     * Convert pattern string to byte array with mask
     * Example: "AA BB ? ? CC" -> bytes={0xAA, 0xBB, 0x00, 0x00, 0xCC}, mask="11001"
     */
    bool ParsePattern(const char* pattern, uint8_t* bytes, char* mask, size_t& length);

    /**
     * Scan memory region for pattern
     * Returns: Address of first match, or 0 if not found
     */
    uintptr_t ScanPattern(uintptr_t baseAddress, size_t regionSize,
                          const uint8_t* pattern, const char* mask, size_t patternLength);

    /**
     * Resolve relative address from pattern match
     * For patterns like "48 8B 1D ? ? ? ?" where bytes at offset are RVA
     */
    uintptr_t ResolveRelativeAddress(uintptr_t matchAddress, int offset, int instructionLength);
}
