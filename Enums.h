#pragma once
enum class LicenseType {
    STOCK,
    EXCLUSIVE,
    NULLTYPE
};
enum class ModerationStatus {
    PENDING,
    APPROVED,
    REJECTED
};
enum class MediaType {
    IMAGE,
    AUDIO,
    VIDEO
};
enum class ColorModel {
    RGB,
    CMYK,
    HSBHSV
};