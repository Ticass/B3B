#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace w2b::textures
{
    // An IWI file's header: WaW writes version 6 (28 bytes), BO1 version 13 (48 bytes, with per-mip gloss
    // values). Both keep format, flags and dimensions at the same offsets, and the formats and flags share values.
    struct IwiFileHeader
    {
        unsigned format, flags, width, height, depth;
        std::size_t dataOffset;
    };

    std::optional<IwiFileHeader> ReadIwiFile(std::string_view blob);
    bool IsWaveletIwi(std::string_view blob);
    std::optional<std::string> CompressedIwiToDds(std::string_view blob);

    struct DdsHeader
    {
        unsigned flags, width, height, pitch, mips, caps, caps2;
        // Flags, FourCC, bit count, and RGBA masks.
        std::array<unsigned, 7> pixelFormat;
    };
    std::string PackDdsHeader(const DdsHeader& header);
}
