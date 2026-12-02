#include "MediaFileFabric.h"
#include <iostream>
#include <memory>
using namespace std;
int mediaFileTypeMenu();
int licenseTypeMenu();
shared_ptr<MediaFile> MediaFileFabric::makeMediaFile(const shared_ptr<User>& user) {
	switch (mediaFileTypeMenu()) {
	case 1: {
		shared_ptr<ImageFile> newMediaFile;
		return newMediaFile->createMediaFile(user);
	}
	case 2: {
		shared_ptr<AudioFile> newMediaFile;
		return newMediaFile->createMediaFile(user);
	}
	case 3: {
		shared_ptr<VideoFile> newMediaFile;
		return newMediaFile->createMediaFile(user);
	}
	case 0: return nullptr;
	}
}