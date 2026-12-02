#include "Catalog.h"
using namespace std;
Catalog::Catalog() {}
Catalog::~Catalog() {}

int Catalog::getFilesCount() { return filesCount; }
vector<shared_ptr<MediaFile>>& Catalog::getFiles_ref() { return files; }

void Catalog::setFilesCount(int FilesCount) { filesCount = FilesCount; }