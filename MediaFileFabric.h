#pragma once
#include <memory>
#include "User.h"
#include "MediaFile.h"
#include "StockImage.h"
#include "StockAudio.h"
#include "StockVideo.h"
#include "ExclusiveImage.h"
#include "ExclusiveAudio.h"
#include "ExclusiveVideo.h"
class MediaFileFabric {
public:
	static std::shared_ptr<MediaFile> makeMediaFile(const std::shared_ptr<User>& user);
};