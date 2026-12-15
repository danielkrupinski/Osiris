#pragma once

#include <MemoryPatterns/PatternTypes/PanoramaImagePanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaImagePanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SetImageFunctionPointer, "8D 4F ? ? 8B C6 ? 8B ? 49 8B CF E8 ? ? ? ?"_patt.add(13).abs()>()
            .template addPattern<ImagePanelConstructorPointer, "? ? ? ? 48 8B C8 EB 03 49 8B ? 48 89"_patt.abs()>()
            .template addPattern<ImagePanelClassSize, "FF 15 ? ? ? ? B9 ? ? ? ? E8 ? ? ? ? 48 85 C0 74 ? 48 8B ? ? ? ? ? 4C"_patt.add(7).read()>()
            .template addPattern<ImagePropertiesOffset, "EB 08 41 C7 47 ? 00 00 80 BF ? 8D ? ?"_patt.add(13).read()>()
            .template addPattern<OffsetToImagePath, "B6 DA 48 81 C1 ? ? ? ?"_patt.add(5).read()>();
    }
};
