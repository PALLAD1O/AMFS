#pragma once
#include <iostream>
#include <filesystem>
#include <conio.h>
#include <string>
#include <vector>
#include <memory>
#include "MediaFile.h"
#include "Catalog.h"
class User {
	inline static int usersCount = 0;
	int userId;
	std::string login;
	std::string password;
	int balance;
	bool isBlocked;
	std::vector<std::shared_ptr<MediaFile>> purchasedFiles;
	std::vector<std::shared_ptr<MediaFile>> uploadedFiles;
public:
	User(int UserId, std::string Login, std::string Password, int Balance, bool IsBlocked);	// Срабатывает при загрузке существующих пользователей
	User(std::string Login, std::string Password);	// Срабатывает при создании новых пользователей
	User(const User& other);	// Срабатывает для управления текущим пользователем
	~User();

	static int getUsersCount();
	int getUserId() const;
	std::string getLogin() const;
	std::string getPassword() const;
	std::string getSecurePassword() const;
	float getBalance() const;
	bool getIsBlocked() const;
	std::vector<std::shared_ptr<MediaFile>>& getPurchasedFiles_ref();
	int getPurchasedFilesCount() const;
	std::vector<std::shared_ptr<MediaFile>>& getUploadedFiles_ref();
	int getUploadedFilesCount() const;
	int getSoldFilesCount() const;

	void setIsBlocked(bool IsBlocked);
	void setUserId(int UserId);
	void setLogin(std::string Login);
	void setPassword(std::string Password);
	void setBalance(int Balance);

	static std::shared_ptr<User> signUp(std::vector<std::shared_ptr<User>>& users);
	static std::shared_ptr<User> logIn(const std::vector<std::shared_ptr<User>>& users);
	static std::shared_ptr<User> userAuthorization(std::vector<std::shared_ptr<User>>& users);

	void changeUserLogin(std::vector<std::shared_ptr<User>>& users);
	void changeUserPassword();
	bool topUpBalance(int funds);
	bool withdrawMoney(int moneyAmount);
	static std::shared_ptr<User> deleteUser(std::shared_ptr<User>& currentUser);
	std::shared_ptr<User> userProfile(std::vector<std::shared_ptr<User>>& users, std::shared_ptr<User>& currentUser);

	int viewUploadedFiles() const;
	std::shared_ptr<MediaFile> saleMediaFile();
	void buyMediaFile(User& user, Catalog& catalog);

	static void saveUsersToFile(const std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fusersname);
	static void loadUsersFromFile(std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fusersname);
};