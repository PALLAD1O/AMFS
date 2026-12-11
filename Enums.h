#pragma once
enum class LicenseType {
    NULLTYPE,
    STOCK,
    EXCLUSIVE
};
enum class ModerationStatus {
    NULLSTATUS,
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
    RGB = 1,
    CMYK,
    HSBHSV
};