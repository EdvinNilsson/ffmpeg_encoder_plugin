#include "h264_nvenc_encoder.h"

const VideoEncoderInfo H264NvencEncoder::encoderInfo = {
    .UUID{0x10, 0x2f, 0x9d, 0x71, 0x19, 0xd7, 0xa8, 0xde, 0x90, 0xb1, 0xff, 0x35, 0x91, 0x4f, 0xaa, 0x36},
    .codecGroup = "H.264",
    .fourCC = 'avc1',
    .encoder = "h264_nvenc",
    .hwAcceleration = Nvenc,
    .qualityModes = CQP | CQ | VBR,
    .qp = {0, 25, 51},
    .presets =
        {
            {0, "p1"},
            {1, "p2"},
            {2, "p3"},
            {3, "p4"},
            {4, "p5"},
            {5, "p6"},
            {6, "p7"},
        },
    .defaultPreset = 3,
    .formats =
        {
            {
                .codecName = "NVENC 8-bit 4:2:0 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_NV12,
            },
            {
                .codecName = "NVENC 10-bit 4:2:0 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_P010,
            },
            {
                .codecName = "NVENC 8-bit 4:2:2 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrUYVY,
                .hSubsampling = 2,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_NV16,
                .pixelFormatRepacker = convertUYVY422ToNV16,
            },
            {
                .codecName = "NVENC 10-bit 4:2:2 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrV210,
                .hSubsampling = 2,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_P210LE,
                .pixelFormatRepacker = convertV210ToP210,
            },
            {
                .codecName = "NVENC 8-bit 4:4:4 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrYUVp,
                .hSubsampling = 1,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV444P,
            },
            {
                .codecName = "NVENC 10-bit 4:4:4 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrYUVp,
                .hSubsampling = 1,
                .vSubsampling = 1,
                .pixelFormat = AV_PIX_FMT_YUV444P10MSBLE,
            },
        },
};

H264NvencEncoder::H264NvencEncoder(const int formatIndex) : FFmpegEncoder(encoderInfo, formatIndex) {}

StatusCode H264NvencEncoder::RegisterCodecs(HostListRef* list) {
    return FFmpegEncoder::RegisterCodecs(list, encoderInfo);
}

StatusCode H264NvencEncoder::GetEncoderSettings(HostPropertyCollectionRef* values, HostListRef* settingsList) {
    return FFmpegEncoder::GetEncoderSettings(values, settingsList, encoderInfo);
}
