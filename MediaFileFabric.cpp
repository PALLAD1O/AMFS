#include <iostream>
#include <memory>
#include <cmath>
#include "User.h"
#include "MediaFileFabric.h"
#include "Enums.h"
using namespace std;
int mediaFileTypeMenu();
int licenseTypeMenu();

shared_ptr<MediaFile> MediaFileFabric::createImageFile(const shared_ptr<User>& user) {
	int width, height, colorModelInt;
	string title, author;
	ColorModel colorModel;
	cout << "Введите название изображения: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора изображения: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
	cout << "Введите ширину изображения в пикселях: ";
	while (!(cin >> width) || width <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите высоту изображения в пикселях: ";
	while (!(cin >> height) || height <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Выберите цветовую модель:\n";
	cout << "\t1. RGB.\n";
	cout << "\t2. CMYK.\n";
	cout << "\t3. HSB/HSV.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> colorModelInt) || colorModelInt < 1 || colorModelInt > 3 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	int fileSize = width * height * colorModelInt;
	shared_ptr<ImageFile> image = make_shared<ImageFile>(title, author, fileSize, user->getUserId(), width, height, colorModel);
	user->getUploadedFiles_ref().push_back(image);
	return image;
}
shared_ptr<MediaFile> MediaFileFabric::createAudioFile(const shared_ptr<User>& user) {
	int duration, bitrate;
	string title, author, genre;
	cout << "Введите название аудио: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора аудио: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
	cout << "Введите продолжительность аудио в секундах: ";
	while (!(cin >> duration) || duration <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите битрейт в кбит/с: ";
	while (!(cin >> bitrate) || bitrate <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	cout << "Введите жанр: ";
	do {
		getline(cin, genre);
		if (genre == "") {
			cout << "Введите корректное название: ";
		}
	} while (genre == "");
	int fileSize = duration * bitrate;
	shared_ptr<AudioFile> audio = make_shared<AudioFile>(title, author, fileSize, user->getUserId(), duration, bitrate, genre);
	user->getUploadedFiles_ref().push_back(audio);
	return audio;
}
shared_ptr<MediaFile> MediaFileFabric::createVideoFile(const shared_ptr<User>& user) {
	int duration, width, height;
	string title, author;
	cout << "Введите название видео: ";
	do {
		getline(cin, title);
		if (title == "") {
			cout << "Введите корректное название: ";
		}
	} while (title == "");
	cout << "Введите имя (псевдоним) автора видео: ";
	do {
		getline(cin, author);
		if (author == "") {
			cout << "Введите корректное имя: ";
		}
	} while (author == "");
	cout << "Введите продолжительность видео в секундах: ";
	while (!(cin >> duration) || duration <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите ширину изображения в пикселях: ";
	while (!(cin >> width) || width <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cout << "Введите высоту изображения в пикселях: ";
	while (!(cin >> height) || height <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int fileSize = width * height * duration;
	shared_ptr<VideoFile> video = make_shared<VideoFile>(title, author, fileSize, user->getUserId(), duration, width, height);
	user->getUploadedFiles_ref().push_back(video);
	return video;
}

shared_ptr<MediaFile> MediaFileFabric::convertImageToStock(const shared_ptr<ImageFile>& image) {
	float price_float;
	int isRoyaltyFree_int;
	bool isRoyaltyFree;
	cout << "Введите цену стокового изображения: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	cout << "Выберите тип лицензии по условиям оплаты:\n";
	cout << "\t1. Royalty-Free.\n";
	cout << "\t2. Rights-Managed.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> isRoyaltyFree_int) || (isRoyaltyFree_int < 1 || isRoyaltyFree_int > 2) || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	isRoyaltyFree = (isRoyaltyFree_int == 1);
	return make_shared<StockImage>(*image, price, isRoyaltyFree);
}
shared_ptr<MediaFile> MediaFileFabric::convertImageToExclusive(const shared_ptr<ImageFile>& image) {
	float price_float;
	cout << "Введите цену эксклюзивного изображения: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	return make_shared<ExclusiveImage>(*image, price);
}
shared_ptr<MediaFile> MediaFileFabric::convertAudioToStock(const shared_ptr<AudioFile>& audio) {
	float price_float;
	int isRoyaltyFree_int;
	bool isRoyaltyFree;
	cout << "Введите цену стокового аудио: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	cout << "Выберите тип лицензии по условиям оплаты:\n";
	cout << "\t1. Royalty-Free.\n";
	cout << "\t2. Rights-Managed.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> isRoyaltyFree_int) || (isRoyaltyFree_int < 1 || isRoyaltyFree_int > 2) || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	isRoyaltyFree = (isRoyaltyFree_int == 1);
	return make_shared<StockAudio>(*audio, price, isRoyaltyFree);
}
shared_ptr<MediaFile> MediaFileFabric::convertAudioToExclusive(const shared_ptr<AudioFile>& audio) {
	float price_float;
	cout << "Введите цену эксклюзивного аудио: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	return make_shared<ExclusiveAudio>(*audio, price);
}
shared_ptr<MediaFile> MediaFileFabric::convertVideoToStock(const shared_ptr<VideoFile>& video) {
	float price_float;
	int isRoyaltyFree_int;
	bool isRoyaltyFree;
	cout << "Введите цену стокового видео: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	cout << "Выберите тип лицензии по условиям оплаты:\n";
	cout << "\t1. Royalty-Free.\n";
	cout << "\t2. Rights-Managed.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> isRoyaltyFree_int) || (isRoyaltyFree_int < 1 || isRoyaltyFree_int > 2) || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	isRoyaltyFree = (isRoyaltyFree_int == 1);
	return make_shared<StockVideo>(*video, price, isRoyaltyFree);
}
shared_ptr<MediaFile> MediaFileFabric::convertVideoToExclusive(const shared_ptr<VideoFile>& video) {
	float price_float;
	cout << "Введите цену эксклюзивного видео: ";
	while (!(cin >> price_float) || price_float <= 0 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	int price = round(price_float * 100);
	return make_shared<ExclusiveVideo>(*video, price);
}

shared_ptr<MediaFile> MediaFileFabric::loadImageFile(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<ImageFile> image = make_shared<ImageFile>(id, title, author, fileSize, uploadDate, ownerId, width, height, colorModel);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(image);
	return image;
}
shared_ptr<MediaFile> MediaFileFabric::loadImageFile(ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<ImageFile> image = make_shared<ImageFile>(id, title, author, fileSize, uploadDate, ownerId, width, height, colorModel);
	return image;
}
shared_ptr<MediaFile> MediaFileFabric::loadAudioFile(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre);
	fileSize = duration * bitrate;
	shared_ptr<AudioFile> audio = make_shared<AudioFile>(id, title, author, fileSize, uploadDate, ownerId, duration, bitrate, genre);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(audio);
	return audio;
}
shared_ptr<MediaFile> MediaFileFabric::loadAudioFile(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre);
	fileSize = duration * bitrate;
	shared_ptr<AudioFile> audio = make_shared<AudioFile>(id, title, author, fileSize, uploadDate, ownerId, duration, bitrate, genre);
	return audio;
}
shared_ptr<MediaFile> MediaFileFabric::loadVideoFile(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<VideoFile> video = make_shared<VideoFile>(id, title, author, fileSize, uploadDate, ownerId, duration, width, height);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(video);
	return video;
}
shared_ptr<MediaFile> MediaFileFabric::loadVideoFile(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<VideoFile> video = make_shared<VideoFile>(id, title, author, fileSize, uploadDate, ownerId, duration, width, height);
	return video;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockImage(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<StockImage> stockImage = make_shared<StockImage>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, width, height, colorModel, downloadCount, (isRoyaltyFreeInt != 0));
	users[ownerId - 1]->getUploadedFiles_ref().push_back(stockImage);
	return stockImage;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockImage(ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<StockImage> stockImage = make_shared<StockImage>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, width, height, colorModel, downloadCount, (isRoyaltyFreeInt != 0));
	return stockImage;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveImage(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	int statusInt, price, buyerId;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<ExclusiveImage> exclusiveImage = make_shared<ExclusiveImage>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, width, height, colorModel, buyerId);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(exclusiveImage);
	return exclusiveImage;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveImage(ifstream& ffiles) {
	int id, ownerId, fileSize, width, height, colorModelInt;
	int statusInt, price, buyerId;
	string title, author, uploadDate;
	ColorModel colorModel;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> width;
	ffiles >> height;
	ffiles >> colorModelInt;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	switch (colorModelInt) {
	case 1: colorModel = ColorModel::RGB;
		break;
	case 2: colorModel = ColorModel::CMYK;
		break;
	case 3: colorModel = ColorModel::HSBHSV;
		break;
	}
	if (colorModelInt == 1) colorModelInt = 3;
	else if (colorModelInt == 2) colorModelInt = 4;
	fileSize = width * height * colorModelInt;
	shared_ptr<ExclusiveImage> exclusiveImage = make_shared<ExclusiveImage>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, width, height, colorModel, buyerId);
	return exclusiveImage;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockAudio(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre, '\t');
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	fileSize = duration * bitrate;
	shared_ptr<StockAudio> stockAudio = make_shared<StockAudio>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, bitrate, genre, downloadCount, (isRoyaltyFreeInt != 0));
	users[ownerId - 1]->getUploadedFiles_ref().push_back(stockAudio);
	return stockAudio;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockAudio(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre, '\t');
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	fileSize = duration * bitrate;
	shared_ptr<StockAudio> stockAudio = make_shared<StockAudio>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, bitrate, genre, downloadCount, (isRoyaltyFreeInt != 0));
	return stockAudio;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveAudio(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	int statusInt, price, buyerId;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre, '\t');
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	fileSize = duration * bitrate;
	shared_ptr<ExclusiveAudio> exclusiveAudio = make_shared<ExclusiveAudio>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, bitrate, genre, buyerId);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(exclusiveAudio);
	return exclusiveAudio;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveAudio(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, bitrate;
	int statusInt, price, buyerId;
	string title, author, uploadDate, genre;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> bitrate;
	ffiles.ignore();
	getline(ffiles, genre, '\t');
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	fileSize = duration * bitrate;
	shared_ptr<ExclusiveAudio> exclusiveAudio = make_shared<ExclusiveAudio>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, bitrate, genre, buyerId);
	return exclusiveAudio;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockVideo(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<StockVideo> stockVideo = make_shared<StockVideo>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, width, height, downloadCount, (isRoyaltyFreeInt != 0));
	users[ownerId - 1]->getUploadedFiles_ref().push_back(stockVideo);
	return stockVideo;
}
shared_ptr<MediaFile> MediaFileFabric::loadStockVideo(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	int statusInt, price, downloadCount, isRoyaltyFreeInt;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> downloadCount;
	ffiles >> isRoyaltyFreeInt;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<StockVideo> stockVideo = make_shared<StockVideo>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, width, height, downloadCount, (isRoyaltyFreeInt != 0));
	return stockVideo;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveVideo(vector<shared_ptr<User>>& users, ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	int statusInt, price, buyerId;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<ExclusiveVideo> exclusiveVideo = make_shared<ExclusiveVideo>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, width, height, buyerId);
	users[ownerId - 1]->getUploadedFiles_ref().push_back(exclusiveVideo);
	return exclusiveVideo;
}
shared_ptr<MediaFile> MediaFileFabric::loadExclusiveVideo(ifstream& ffiles) {
	int id, ownerId, fileSize, duration, width, height;
	int statusInt, price, buyerId;
	string title, author, uploadDate;
	ffiles >> id;
	ffiles.ignore();
	getline(ffiles, title, '\t');
	getline(ffiles, author, '\t');
	getline(ffiles, uploadDate, '\t');
	ffiles >> ownerId;
	ffiles >> duration;
	ffiles >> width;
	ffiles >> height;
	ffiles >> statusInt;
	ffiles >> price;
	ffiles >> buyerId;
	ffiles.ignore();
	fileSize = width * height * duration;
	shared_ptr<ExclusiveVideo> exclusiveVideo = make_shared<ExclusiveVideo>(id, title, author, price, fileSize, uploadDate, static_cast<ModerationStatus>(statusInt), ownerId, duration, width, height, buyerId);
	return exclusiveVideo;
}

shared_ptr<MediaFile> MediaFileFabric::makeMediaFile(const shared_ptr<User>& user) {
	switch (mediaFileTypeMenu()) {
	case 1: return createImageFile(user);
	case 2: return createAudioFile(user);
	case 3: return createVideoFile(user);
	case 0: return nullptr;
	}
}

shared_ptr<MediaFile> MediaFileFabric::convertToSale(shared_ptr<MediaFile> file) {
	int license = licenseTypeMenu();
	if (license == 0) return file;
	if (shared_ptr<ImageFile> imageFile = dynamic_pointer_cast<ImageFile>(file)) {
		if (license == 1) return convertImageToStock(imageFile);
		else return convertImageToExclusive(imageFile);
	} else if (shared_ptr<AudioFile> audioFile = dynamic_pointer_cast<AudioFile>(file)) {
		if (license == 1) return convertAudioToStock(audioFile);
		else return convertAudioToExclusive(audioFile);
	} else if (shared_ptr<VideoFile> videoFile = dynamic_pointer_cast<VideoFile>(file)) {
		if (license == 1) return convertVideoToStock(videoFile);
		else return convertVideoToExclusive(videoFile);
	}
	cout << "Не обработано!\n";
}

void MediaFileFabric::saveMediaFilesToFile(const vector<shared_ptr<MediaFile>>& files, const filesystem::path& ffilesname) {
	ofstream ffiles;
	ffiles.open(ffilesname, ios::out);
	for (const shared_ptr<MediaFile>& file : files) file->saveMediaFileToFile(ffiles);
	ffiles.close();
}
void MediaFileFabric::saveMediaFilesToFile(queue<shared_ptr<MediaFile>> files, const filesystem::path& funcheckedname) {
	ofstream ffiles;
	ffiles.open(funcheckedname, ios::out);
	while (!files.empty()) {
		files.front()->saveMediaFileToFile(ffiles);
		files.pop();
	}
	ffiles.close();
}
void MediaFileFabric::loadMediaFilesFromFile(vector<shared_ptr<User>>& users, vector<shared_ptr<MediaFile>>& files, const filesystem::path& ffilesname) {
	ifstream ffiles;
	string type;
	ffiles.open(ffilesname, ios::in);
	while (getline(ffiles, type, '\t')) {
		if (type == "IMAGE_FILE") {
			files.push_back(loadImageFile(users, ffiles));
		} else if (type == "AUDIO_FILE") {
			files.push_back(loadAudioFile(users, ffiles));
		} else if (type == "VIDEO_FILE") {
			files.push_back(loadVideoFile(users, ffiles));
		} else if (type == "STOCK_IMAGE") {
			files.push_back(loadStockImage(users, ffiles));
		} else if (type == "EXCLUSIVE_IMAGE") {
			files.push_back(loadExclusiveImage(users, ffiles));
		} else if (type == "STOCK_AUDIO") {
			files.push_back(loadStockAudio(users, ffiles));
		} else if (type == "EXCLUSIVE_AUDIO") {
			files.push_back(loadExclusiveAudio(users, ffiles));
		} else if (type == "STOCK_VIDEO") {
			files.push_back(loadStockVideo(users, ffiles));
		} else if (type == "EXCLUSIVE_VIDEO") {
			files.push_back(loadExclusiveVideo(users, ffiles));
		}
	}
	ffiles.clear();
	ffiles.close();
	return;
}
void MediaFileFabric::loadMediaFilesFromFile(vector<shared_ptr<MediaFile>>& files, const filesystem::path& ffilesname) {
	ifstream ffiles;
	string type;
	ffiles.open(ffilesname, ios::in);
	while (getline(ffiles, type, '\t')) {
		if (type == "IMAGE_FILE") {
			files.push_back(loadImageFile(ffiles));
		} else if (type == "AUDIO_FILE") {
			files.push_back(loadAudioFile(ffiles));
		} else if (type == "VIDEO_FILE") {
			files.push_back(loadVideoFile(ffiles));
		} else if (type == "STOCK_IMAGE") {
			files.push_back(loadStockImage(ffiles));
		} else if (type == "EXCLUSIVE_IMAGE") {
			files.push_back(loadExclusiveImage(ffiles));
		} else if (type == "STOCK_AUDIO") {
			files.push_back(loadStockAudio(ffiles));
		} else if (type == "EXCLUSIVE_AUDIO") {
			files.push_back(loadExclusiveAudio(ffiles));
		} else if (type == "STOCK_VIDEO") {
			files.push_back(loadStockVideo(ffiles));
		} else if (type == "EXCLUSIVE_VIDEO") {
			files.push_back(loadExclusiveVideo(ffiles));
		}
	}
	ffiles.clear();
	ffiles.close();
	return;
}
void MediaFileFabric::loadMediaFilesFromFile(queue<shared_ptr<MediaFile>>& files, const filesystem::path& funcheckedname) {
	ifstream ffiles;
	string type;
	ffiles.open(funcheckedname, ios::in);
	while (getline(ffiles, type, '\t')) {
		if (type == "IMAGE_FILE") {
			files.push(loadImageFile(ffiles));
		} else if (type == "AUDIO_FILE") {
			files.push(loadAudioFile(ffiles));
		} else if (type == "VIDEO_FILE") {
			files.push(loadVideoFile(ffiles));
		} else if (type == "STOCK_IMAGE") {
			files.push(loadStockImage(ffiles));
		} else if (type == "EXCLUSIVE_IMAGE") {
			files.push(loadExclusiveImage(ffiles));
		} else if (type == "STOCK_AUDIO") {
			files.push(loadStockAudio(ffiles));
		} else if (type == "EXCLUSIVE_AUDIO") {
			files.push(loadExclusiveAudio(ffiles));
		} else if (type == "STOCK_VIDEO") {
			files.push(loadStockVideo(ffiles));
		} else if (type == "EXCLUSIVE_VIDEO") {
			files.push(loadExclusiveVideo(ffiles));
		}
	}
	ffiles.clear();
	ffiles.close();
	return;
}