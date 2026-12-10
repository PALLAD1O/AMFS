#pragma once
#include <iostream>
#include <filesystem>
#include <conio.h>
#include <string>
#include <vector>
#include <memory>
#include <exception>
#include "MediaFile.h"
class Purchase;
class InsufficientFundsException : public std::exception {
private:
	std::string message;
public:
	explicit InsufficientFundsException(const std::string& msg) : message(msg) {}
	const char* what() const noexcept override { return message.c_str(); }
};
class User {
	inline static int usersCount = 0;
	int userId;
	std::string login;
	std::string password;
	int balance;
	int soldFilesCount;
	bool isBlocked;
	std::vector<std::shared_ptr<MediaFile>> purchasedFiles;
	std::vector<std::shared_ptr<MediaFile>> uploadedFiles;
public:
	User(int UserId, std::string Login, std::string Password, int Balance, int SoldFilesCount, bool IsBlocked);
	User(std::string Login, std::string Password);
	User(const User& other);
	~User();

	static int getUsersCount();
	int getUserId() const;
	std::string getLogin() const;
	std::string getPassword() const;
	std::string getSecurePassword() const;
	float getBalance() const;
	bool getIsBlocked() const;
	std::vector<std::shared_ptr<MediaFile>>& getPurchasedFiles_ref();
	std::vector<std::shared_ptr<MediaFile>> getPurchasedFiles();
	int getPurchasedFilesCount() const;
	std::vector<std::shared_ptr<MediaFile>>& getUploadedFiles_ref();
	std::vector<std::shared_ptr<MediaFile>> getUploadedFiles();
	int getUploadedFilesCount() const;
	int getSoldFilesCount() const;

	void setIsBlocked(bool IsBlocked);
	void setUserId(int UserId);
	void setLogin(std::string Login);
	void setPassword(std::string Password);
	void setBalance(int Balance);
	void setSoldFilesCount(int SoldFilesCount);

	static std::shared_ptr<User> signUp(std::vector<std::shared_ptr<User>>& users);
	static std::shared_ptr<User> logIn(const std::vector<std::shared_ptr<User>>& users);
	static std::shared_ptr<User> userAuthorization(std::vector<std::shared_ptr<User>>& users);

	void changeUserLogin(std::vector<std::shared_ptr<User>>& users);
	void changeUserPassword();
	bool topUpBalance(int funds);
	bool withdrawMoney(int moneyAmount);
	bool deleteUser();
	bool userProfile(std::vector<std::shared_ptr<User>>& users);

	int viewUploadedFiles(bool canel = false) const;
	int filesTable(std::vector<std::shared_ptr<MediaFile>>& files, bool canel = false) const;
	std::shared_ptr<MediaFile> saleMediaFile();
	void delistMediaFile();
	void buyMediaFile(std::vector<std::shared_ptr<MediaFile>>& catalog, std::vector<std::shared_ptr<User>>& users, std::vector<std::shared_ptr<Purchase>>& purchases);

	void editMediaFile();
	void deleteUploadedFile();
	void deletePurchasedFile(std::vector<std::shared_ptr<Purchase>>& allPurchases);
	void searchFiles(const std::vector<std::shared_ptr<MediaFile>>& files);
	void sortFiles(const std::vector<std::shared_ptr<MediaFile>>& files);
	void filterFiles(const std::vector<std::shared_ptr<MediaFile>>& files);

	static void saveUsersToFile(const std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fusersname);
	static void loadUsersFromFile(std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fusersname);
};