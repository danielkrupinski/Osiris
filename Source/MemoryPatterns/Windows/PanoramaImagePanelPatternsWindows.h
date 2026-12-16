#pragma once

#include <MemoryPatterns/PatternTypes/PanoramaImagePanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaImagePanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(SetImageFunctionPointer, "8D 4F ? ? 8B C6 ? 8B ? 49 8B CF E8 ? ? ? ?"_patt.add(13).abs())
            .ADD_PATTERN(ImagePanelConstructorPointer, "? ? ? ? 48 8B C8 EB 03 49 8B ? 48 89"_patt.abs())
            .ADD_PATTERN(ImagePanelClassSize, "FF 15 ? ? ? ? B9 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B ? ? ? ? ? 4C"_patt.add(7).read())
            .ADD_PATTERN(ImagePropertiesOffset, "EB 08 41 C7 47 ? 00 00 80 BF ? 8D ? ?"_patt.add(13).read())
            .ADD_PATTERN(OffsetToImagePath, "B6 DA 48 81 C1 ? ? ? ?"_patt.add(5).read());
    }
};
