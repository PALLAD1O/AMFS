#include <iostream>
#include <iomanip>
#include <fstream>
#include <filesystem>
#include <conio.h>
#include "Admin.h"
#include "Enums.h"
using namespace std;

string cinPassword();
int logInOrSignUp();
void wait();

Admin::Admin(int AdminId, string Login, string Password, int ModerationCount) : adminId(AdminId), login(Login), password(Password), moderationCount(ModerationCount) {
	adminsCount++;
}
Admin::Admin(string Login, string Password) : adminId(++adminsCount), login(Login), password(Password), moderationCount(0) {}
Admin::Admin(const Admin& other) : adminId(other.adminId), login(other.login), password(other.password), moderationCount(other.moderationCount) {}
Admin::~Admin() {}

int Admin::getAdminsCount() { return adminsCount; }
int Admin::getAdminId() const { return adminId; }
string Admin::getLogin() const { return login; }
string Admin::getPassword() const { return password; }
string Admin::getSecurePassword() const {
	string securePassword;
	for (int i = 0; i < password.size(); i++) securePassword += "*";
	return securePassword;
}
int Admin::getModerationCount() const { return moderationCount; }

void Admin::setAdminId(int AdminId) { adminId = AdminId; }
void Admin::setLogin(string Login) { login = Login; }
void Admin::setPassword(string Password) { password = Password; }
void Admin::setModerationCount(int ModerationCount) { moderationCount = ModerationCount; }

shared_ptr<Admin> Admin::signUp(vector<shared_ptr<Admin>>& admins, const filesystem::path fkeyname) {
	string login, password_1, password_2;
	ifstream fkey;
	bool isOccupied = true;
	while (isOccupied) {
		isOccupied = false;
		cout << "Введите имя администратора: ";
		getline(cin, login);
		if (login == "") {
			cout << "Вы отменили выбор!\n";
			wait();
			return nullptr;
		}
		for (const shared_ptr<Admin>& admin : admins) {
			if (admin->getLogin() == login) {
				cout << "Это имя администратора уже занято!\n";
				isOccupied = true;
				break;
			}
		}
	}
	do {
		cout << "Введите пароль: ";
		password_1 = cinPassword();
		if (password_1 == "") {
			cout << "Пароль не может быть пустым\n";
			password_2 = "password_2 != password_1";
			continue;
		}
		cout << "Повторите пароль: ";
		password_2 = cinPassword();
		if (password_1 != password_2) cout << "Пароли не совпадают. Введите пароль, который вы сможете запомнить...\n";
	} while (password_1 != password_2);
	cout << "Введите ключ доступа: ";
	string key_file, key = cinPassword();
	fkey.open(fkeyname, ios::in);
	fkey.clear();
	getline(fkey, key_file, '\n');
	fkey.clear();
	fkey.close();
	if (key == key_file) {
		shared_ptr<Admin> newAdmin = make_shared<Admin>(login, password_1);
		admins.push_back(newAdmin);
		return newAdmin;
	}
	cout << "Неверный ключ доступа!\n";
	wait();
	return nullptr;
}
shared_ptr<Admin> Admin::logIn(const vector<shared_ptr<Admin>>& admins) {
	string login, password;
	cout << "Введите имя пользователя: ";
	getline(cin, login);
	if (login == "") {
		cout << "Вы отменили выбор!\n";
		wait();
		return nullptr;
	}
	cout << "Введите пароль: ";
	password = cinPassword();
	for (const shared_ptr<Admin>& admin : admins) if (admin->getLogin() == login) if (admin->getPassword() == password) return admin;
	cout << "Неверный логин или пароль!\n";
	wait();
	return nullptr;
}
shared_ptr<Admin> Admin::adminAuthorization(vector<shared_ptr<Admin>>& admins, const filesystem::path fkeyname) {
	switch (logInOrSignUp()) {
	case 1: return logIn(admins);
	case 2: return signUp(admins, fkeyname);
	case 0: cout << "Вы отменили выбор!\n";
		wait();
		return nullptr;
	}
}

void Admin::changeAdminLogin(vector<shared_ptr<Admin>>& admins) {
	string new_login;
	bool isOccupied = true;
	while (isOccupied) {
		isOccupied = false;
		cout << "Введите имя администратора: ";
		getline(cin, new_login);
		if (new_login == "") {
			cout << "Вы отменили выбор!\n";
			wait();
			return;
		}
		for (const shared_ptr<Admin>& admin : admins) {
			if (admin->getLogin() == new_login) {
				cout << "Это имя администратора уже занято!\n";
				isOccupied = true;
				break;
			}
		}
	}
	setLogin(new_login);
	cout << "Логин успешно изменён!\n";
	wait();
}
void Admin::changeAdminPassword() {
	string password_1, password_2, password_3, currentPassword = getPassword();
	cout << "Введите текущий пароль: ";
	password_3 = cinPassword();
	if (password_3 == "") {
		cout << "Вы отменили выбор!\n";
		wait();
		return;
	}
	do {
		if (password_3 != currentPassword) {
			cout << "Неверный пароль!\n";
			wait();
			return;
		}
		cout << "Введите новый пароль: ";
		password_1 = cinPassword();
		if (password_1 == "") {
			cout << "Вы отменили выбор!\n";
			wait();
			return;
		}
		cout << "Повторите пароль: ";
		password_2 = cinPassword();
		if (password_1 != password_2) cout << "Пароли не совпадают. Введите пароль, который вы сможете запомнить...\n";
	} while (password_1 != password_2);
	setPassword(password_1);
	cout << "Пароль успешно изменён!\n";
	wait();
}
bool Admin::deleteAdmin(vector<shared_ptr<Admin>>& admins, const filesystem::path fkeyname) {
	ifstream fkey;
	int sw;
	cout << "Вы уверены, что хотите удалить этот аккаунт? Аккаунт администратора восстановлению не подлежит:\n";
	cout << "\t1. Удалить аккаунт\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 1 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		wait();
		return false;
	}
	cout << "Введите пароль: ";
	string password = cinPassword();
	cout << "Введите ключ доступа: ";
	string key_file, key = cinPassword();
	fkey.open(fkeyname, ios::in);
	fkey.clear();
	getline(fkey, key_file, '\n');
	fkey.clear();
	fkey.close();
	if (password == getPassword() && key == key_file) {
		erase_if(admins, [this](const shared_ptr<Admin>& admin) { return admin->getLogin() == getLogin(); });
		cout << "Аккаунт безвозвратно удалён!\n";
		wait();
		return true;
	} else {
		cout << "Неверный ключ доступа или пароль!\n";
		wait();
		return false;
	}
}
bool Admin::adminProfile(vector<shared_ptr<Admin>>& admins, const filesystem::path fkeyname) {
	int sw;
	while (true) {
		system("cls");
		cout << "\t\t\t\t\tПрофиль администратора: " << getLogin() << "\n\n";
		cout << "ID: " << getAdminId() << "\n";
		cout << "Логин: " << getLogin() << "\n";
		cout << "Пароль: " << getSecurePassword() << "\n";
		cout << "Количество проверенных файлов: " << getModerationCount() << "\n";
		cout << "Меню:\n";
		cout << "\t1. Изменить логин\n";
		cout << "\t2. Изменить пароль\n";
		cout << "\t3. Удалить аккаунт\n";
		cout << "\t0. Назад\n";
		cout << "Ваш выбор: ";
		while (!(cin >> sw) || sw < 0 || sw > 3 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		switch (sw) {
		case 1: changeAdminLogin(admins);
			break;
		case 2: changeAdminPassword();
			break;
		case 3: if (deleteAdmin(admins, fkeyname)) return true;
		case 0: return false;
		}
	}
}

int Admin::allUsersList(const vector<shared_ptr<User>>& users, bool canel) {
	cout << setfill('-') << "+" << setw(93) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(92) << /* 38 пробелов */ "                                      Все пользователи" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(13) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(48) << /* 21 пробел */ "                     Логин" << "|" << setw(12) << /* по 3 пробела */ "   Статус   " << "|" << setw(9) << "Загружено" << "|" << setw(7) << "Продано" << "|" << setw(7) << "Куплено" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(13) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<User> user : users) cout << left << "|" << setw(4) << user->getUserId() << "|" << setw(48) << user->getLogin() << "|" << setw(12) << (user->getIsBlocked() ? "Заблокирован" : /* 2 пробела */ "  Активен") << "|" << setw(9) << user->getUploadedFilesCount() << "|" << setw(7) << user->getSoldFilesCount() << "|" << setw(7) << user->getPurchasedFilesCount() << "|" << "\n" << right;
	if (users.size() == 0) {
		cout << left << "|" << setw(92) << "\tНет ни одного пользовательского аккаунта" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(93) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(5) << "+" << setw(49) << "+" << setw(13) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << /* по 2 пробела */ "  0  " << "|" << setw(86) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(93) << "+" << "\n" << setfill(' ');
	}
	return users.size();
}
int Admin::blockedUsersList(const vector<shared_ptr<User>>& users, bool canel) {
	int k = 0;
	cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(85) << /* 28 пробелов */ "                            Заблокированные пользователи" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(48) << /* 21 пробел */ "                     Логин" << "|" << setw(9) << "Загружено" << "|" << setw(7) << "Продано" << "|" << setw(7) << "Куплено" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<User> user : users) if (user->getIsBlocked()) cout << left << "|" << setw(5) << ++k << "|" << setw(4) << user->getUserId() << "|" << setw(48) << user->getLogin() << "|" << setw(9) << user->getUploadedFilesCount() << "|" << setw(7) << user->getSoldFilesCount() << "|" << setw(7) << user->getPurchasedFilesCount() << "|" << "\n" << right;
	if (k == 0) {
		cout << left << "|" << setw(85) << "\tНет заблокированных пользователей" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << /* по 2 пробела */ "  0  " << "|" << setw(79) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	}
	return k;
}
int Admin::activeUsersList(const vector<shared_ptr<User>>& users, bool canel) {
	int k = 0;
	cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(85) << /* 32 пробела */ "                                Активные пользователи" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(48) << /* 21 пробел */ "                     Логин" << "|" << setw(9) << "Загружено" << "|" << setw(7) << "Продано" << "|" << setw(7) << "Куплено" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<User> user : users) if (!user->getIsBlocked()) cout << left << "|" << setw(5) << ++k << "|" << setw(4) << user->getUserId() << "|" << setw(48) << user->getLogin() << "|" << setw(9) << user->getUploadedFilesCount() << "|" << setw(7) << user->getSoldFilesCount() << "|" << setw(7) << user->getPurchasedFilesCount() << "|" << "\n" << right;
	if (k == 0) {
		cout << left << "|" << setw(85) << "\tНет активных пользователей" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(10) << "+" << setw(8) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << /* по 2 пробела */ "  0  " << "|" << setw(79) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(86) << "+" << "\n" << setfill(' ');
	}
	return k;
}
void Admin::blockUser(vector<shared_ptr<User>>& users, const filesystem::path fkeyname) {
	int sw, k = 0;
	ifstream fkey;
	int activeUsersCount = Admin::activeUsersList(users, true);
	cout << "Выберите номер пользователя: ";
	while (!(cin >> sw) || sw < 0 || sw > activeUsersCount || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		wait();
		return;
	}
	cout << "Введите ключ доступа: ";
	string file_key, key = cinPassword();
	fkey.open(fkeyname, ios::in);
	fkey.clear();
	getline(fkey, file_key);
	fkey.clear();
	fkey.close();
	if (key == file_key) {
		for (shared_ptr<User>& user : users) {
			if (!user->getIsBlocked()) {
				if (++k == sw) {
					user->setIsBlocked(true);
					cout << "Пользователь " << user->getLogin() << " заблокирован!\n";
					wait();
					return;
				}
			}
		}
	} else {
		cout << "Неверный ключ доступа или пароль!\n";
		wait();
		return;
	}
}
void Admin::unblockUser(vector<shared_ptr<User>>& users, const filesystem::path fkeyname) {
	int sw, k = 0;
	ifstream fkey;
	int blockedUsersCount = Admin::blockedUsersList(users, true);
	cout << "Выберите номер пользователя: ";
	while (!(cin >> sw) || sw < 0 || sw > blockedUsersCount || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		wait();
		return;
	}
	cout << "Введите ключ доступа: ";
	string file_key, key = cinPassword();
	fkey.open(fkeyname, ios::in);
	fkey.clear();
	getline(fkey, file_key);
	fkey.clear();
	fkey.close();
	if (key == file_key) {
		for (shared_ptr<User>& user : users) {
			if (user->getIsBlocked()) {
				if (++k == sw) {
					user->setIsBlocked(false);
					cout << "Пользователь " << user->getLogin() << " разблокирован!\n";
					wait();
					return;
				}
			}
		}
	} else {
		cout << "Неверный ключ доступа!\n";
		wait();
		return;
	}
}
void Admin::userManagement(vector<shared_ptr<User>>& users, const filesystem::path fkeyname) {
	int sw;
	while (true) {
		system("cls");
		cout << "Меню управления пользователями:\n";
		cout << "\t1. Список всех пользователей\n";
		cout << "\t2. Список заблокированных пользователей\n";
		cout << "\t3. Список активных пользователей\n";
		cout << "\t4. Заблокировать пользователя\n";
		cout << "\t5. Разблокировать пользователя\n";
		cout << "\t0. Назад\n";
		cout << "Ваш выбор: ";
		while (!(cin >> sw) || sw < 0 || sw > 5 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		switch (sw) {
		case 1: Admin::allUsersList(users);
			wait();
			break;
		case 2: Admin::blockedUsersList(users);
			wait();
			break;
		case 3: Admin::activeUsersList(users);
			wait();
			break;
		case 4: Admin::blockUser(users, fkeyname);
			break;
		case 5: Admin::unblockUser(users, fkeyname);
			break;
		case 0:	return;
		}
	}
}

int Admin::uncheckedFilesTable(queue<shared_ptr<MediaFile>> uncheckedFiles, bool canel) {
	int k = 0, uncheckedFilesCount = uncheckedFiles.size();
	cout << setfill('-') << "+" << setw(104) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(103) << /* 33 пробела */ "                                 Не проверенные медиафайлы" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(14) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(13) << "Дата загрузки" << "|" << setw(12) << "ID владельца" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(14) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	if (uncheckedFilesCount == 0) {
		cout << left << "|" << setw(103) << "Нет ни одного не проверенного файла!" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(104) << "+" << "\n" << setfill(' ');
	} else {
		while (!uncheckedFiles.empty()) {
			cout << left << "|" << setw(5) << ++k << "|" << setw(4) << uncheckedFiles.front()->getId() << "|" << setw(32) << uncheckedFiles.front()->getTitle() << "|" << setw(32) << uncheckedFiles.front()->getAuthor() << "|" << setw(13) << uncheckedFiles.front()->getUploadDate() << "|" << setw(12) << uncheckedFiles.front()->getOwnerId() << "|" << "\n" << right;
			uncheckedFiles.pop();
		}
		cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(14) << "+" << setw(13) << "+" << "\n" << setfill(' ');
	}
	if (canel) {
		cout << left << "|" << setw(5) << /* по 2 пробела */ "  0  " << "|" << setw(96) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(104) << "+" << "\n" << setfill(' ');
	}
	return uncheckedFilesCount;
}
void Admin::checkFiles(queue<shared_ptr<MediaFile>>& uncheckedFiles, vector<shared_ptr<MediaFile>>& catalog) {
	int sw;
	while (!uncheckedFiles.empty()) {
		system("cls");
		uncheckedFiles.front()->informationToCheck();
		cout << "\tПрошёл ли файл модерацию?\n";
		cout << "\t\t1. Да.\n";
		cout << "\t\t2. Нет.\n";
		cout << "\t\t0. Выйти в меню администратора.\n";
		cout << "\tВаш выбор: ";
		while (!(cin >> sw) || sw < 0 || sw > 2) {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		switch (sw) {
		case 1: uncheckedFiles.front()->setModerationStatus(ModerationStatus::APPROVED);
			catalog.push_back(uncheckedFiles.front());
			moderationCount++;
			uncheckedFiles.pop();
			break;
		case 2:uncheckedFiles.front()->setModerationStatus(ModerationStatus::REJECTED);
			uncheckedFiles.pop();
			break;
		case 0: return;
		}
	}
	system("cls");
	cout << "Все файлы прошли модерацию!\n";
	return;
}

void Admin::saveAdminsToFile(const vector<shared_ptr<Admin>>& admins, const filesystem::path fadminsname) {
	ofstream fadmins;
	fadmins.open(fadminsname, ios::out);
	for (const shared_ptr<Admin>& admin : admins) fadmins << admin->getAdminId() << "\t" << admin->getLogin() << "\t" << admin->getPassword() << "\t" << admin->getModerationCount() << "\n";
	fadmins.close();
}
void Admin::loadAdminsFromFile(vector<shared_ptr<Admin>>& admins, const filesystem::path fadminsname) {
	ifstream fadmins;
	int id, moderationCount;
	string login, password;
	admins.clear();
	fadmins.open(fadminsname, ios::in);
	while (fadmins >> id) {
		fadmins.ignore();
		getline(fadmins, login, '\t');
		getline(fadmins, password, '\t');
		fadmins >> moderationCount;
		fadmins.ignore();
		admins.push_back(make_shared<Admin>(id, login, password, moderationCount));
	}
	fadmins.close();
}