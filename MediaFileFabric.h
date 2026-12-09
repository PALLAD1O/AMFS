#pragma once
#include <fstream>
#include <filesystem>
#include <vector>
#include <memory>
#include <queue>
#include "MediaFile.h"
#include "StockImage.h"
#include "StockAudio.h"
#include "StockVideo.h"
#include "ExclusiveImage.h"
#include "ExclusiveAudio.h"
#include "ExclusiveVideo.h"
class User;
class MediaFileFabric {
	static std::shared_ptr<MediaFile> createImageFile(const std::shared_ptr<User>& user);
	static std::shared_ptr<MediaFile> createAudioFile(const std::shared_ptr<User>& user);
	static std::shared_ptr<MediaFile> createVideoFile(const std::shared_ptr<User>& user);

	static std::shared_ptr<MediaFile> convertImageToStock(const std::shared_ptr<ImageFile>& image);
	static std::shared_ptr<MediaFile> convertImageToExclusive(const std::shared_ptr<ImageFile>& image);
	static std::shared_ptr<MediaFile> convertAudioToStock(const std::shared_ptr<AudioFile>& audio);
	static std::shared_ptr<MediaFile> convertAudioToExclusive(const std::shared_ptr<AudioFile>& audio);
	static std::shared_ptr<MediaFile> convertVideoToStock(const std::shared_ptr<VideoFile>& video);
	static std::shared_ptr<MediaFile> convertVideoToExclusive(const std::shared_ptr<VideoFile>& video);

	static std::shared_ptr<MediaFile> loadImageFile(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadImageFile(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadAudioFile(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadAudioFile(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadVideoFile(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadVideoFile(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockImage(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockImage(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveImage(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveImage(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockAudio(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockAudio(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveAudio(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveAudio(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockVideo(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadStockVideo(std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveVideo(std::vector<std::shared_ptr<User>>& users, std::ifstream& ffiles);
	static std::shared_ptr<MediaFile> loadExclusiveVideo(std::ifstream& ffiles);
public:
	static std::shared_ptr<MediaFile> makeMediaFile(const std::shared_ptr<User>& user);

	static std::shared_ptr<MediaFile> convertToSale(std::shared_ptr<MediaFile> file);

	static void saveMediaFilesToFile(const std::vector<std::shared_ptr<MediaFile>>& files, const std::filesystem::path& ffilesname);
	static void saveMediaFilesToFile(std::queue<std::shared_ptr<MediaFile>> files, const std::filesystem::path& funcheckedname);
	static void loadMediaFilesFromFile(std::vector<std::shared_ptr<User>>& users, std::vector<std::shared_ptr<MediaFile>>& files, const std::filesystem::path& ffilesname);
	static void loadMediaFilesFromFile(std::vector<std::shared_ptr<MediaFile>>& files, const std::filesystem::path& ffilesname);
	static void loadMediaFilesFromFile(std::queue<std::shared_ptr<MediaFile>>& files, const std::filesystem::path& funcheckedname);
};