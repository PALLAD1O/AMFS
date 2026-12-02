#pragma once
#include <vector>
#include <memory>
#include "MediaFile.h"
class Catalog {
	int filesCount = 0;
	std::vector<std::shared_ptr<MediaFile>> files;
	Catalog(const Catalog& other);
public:
	Catalog();
	~Catalog();

	int getFilesCount();
	std::vector<std::shared_ptr<MediaFile>>& getFiles_ref();

	void setFilesCount(int FilesCount);
};