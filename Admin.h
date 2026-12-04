#pragma once
#include <string>
#include <vector>
#include <memory>
#include <queue>
#include "MediaFile.h"
#include "Catalog.h"
#include "User.h"
class Admin {
	inline static int adminsCount = 0;
	int adminId;
	std::string login;
	std::string password;
	int moderationCount;
public:
	Admin(int AdminId, std::string Login, std::string Password, int ModerationCount);
	Admin(std::string Login, std::string Password);
	Admin(const Admin& other);
	~Admin();

	static int getAdminsCount();
	int getAdminId() const;
	std::string getLogin() const;
	std::string getPassword() const;
	std::string getSecurePassword() const;
	int getModerationCount() const;

	void setAdminId(int AdminId);
	void setLogin(std::string Login);
	void setPassword(std::string Password);
	void setModerationCount(int ModerationCount);

	static std::shared_ptr<Admin> signUp(std::vector<std::shared_ptr<Admin>>& admins, const std::filesystem::path fkeyname);
	static std::shared_ptr<Admin> logIn(const std::vector<std::shared_ptr<Admin>>& admins);
	static std::shared_ptr<Admin> adminAuthorization(std::vector<std::shared_ptr<Admin>>& admins, const std::filesystem::path fkeyname);

	void changeAdminLogin(std::vector<std::shared_ptr<Admin>>& admins);
	void changeAdminPassword();
	std::shared_ptr<Admin> deleteAdmin(std::vector<std::shared_ptr<Admin>>& admins, std::shared_ptr<Admin>& currentAdmin, const std::filesystem::path fkeyname);
	std::shared_ptr<Admin> adminProfile(std::vector<std::shared_ptr<Admin>>& admins, std::shared_ptr<Admin>& currentAdmin, const std::filesystem::path fkeyname);

	static int allUsersList(const std::vector<std::shared_ptr<User>>& users);
	static int blockedUsersList(const std::vector<std::shared_ptr<User>>& users);
	static int activeUsersList(const std::vector<std::shared_ptr<User>>& users);
	static void blockUser(std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fkeyname);
	static void unblockUser(std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fkeyname);
	static void userManagement(std::vector<std::shared_ptr<User>>& users, const std::filesystem::path fkeyname);

	static int uncheckedFilesTable(std::queue<std::shared_ptr<MediaFile>>& uncheckedFiles);
	static void checkingFiles(std::queue<std::shared_ptr<MediaFile>>& uncheckedFiles, Catalog& catalog);

	static void saveAdminsToFile(const std::vector<std::shared_ptr<Admin>>& admins, const std::filesystem::path fadminsname);
	static void loadAdminsFromFile(std::vector<std::shared_ptr<Admin>>& admins, const std::filesystem::path fadminsname);
};