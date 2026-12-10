#include <iostream>
#include <fstream>
#include <filesystem>
#include <cmath>
#include <conio.h>
#include "User.h"
#include "MediaFileFabric.h"
#include "Purchase.h"
using namespace std;

string cinPassword();
int logInOrSignUp();
void wait();

User::User(int UserId, string Login, string Password, int Balance, int SoldFilesCount, bool IsBlocked) : login(Login), password(Password), userId(UserId), balance(Balance), soldFilesCount(SoldFilesCount), isBlocked(IsBlocked) {
	usersCount++;
}
User::User(string Login, string Password) : login(Login), password(Password), userId(++usersCount), isBlocked(false), soldFilesCount(0), balance(0) {}
User::User(const User& other) : login(other.login), password(other.password), userId(other.userId), isBlocked(other.isBlocked), soldFilesCount(other.soldFilesCount), balance(other.balance) {}
User::~User() {}

int User::getUsersCount() { return usersCount; }
int User::getUserId() const { return userId; }
string User::getLogin() const { return login; }
string User::getPassword() const { return password; }
string User::getSecurePassword() const {
	string securePassword;
	for (int i = 0; i < password.size(); i++) securePassword += "*";
	return securePassword;
}
float User::getBalance() const { return balance / 100.0; }
bool User::getIsBlocked() const { return isBlocked; }
vector<shared_ptr<MediaFile>>& User::getPurchasedFiles_ref() { return purchasedFiles; }
int User::getPurchasedFilesCount() const { return purchasedFiles.size(); }
vector<shared_ptr<MediaFile>>& User::getUploadedFiles_ref() { return uploadedFiles; }
int User::getUploadedFilesCount() const { return uploadedFiles.size(); }
int User::getSoldFilesCount() const { return soldFilesCount; }

void User::setIsBlocked(bool IsBlocked) { isBlocked = IsBlocked; }
void User::setUserId(int UserId) { userId = UserId; }
void User::setLogin(string Login) { login = Login; }
void User::setPassword(string Password) { password = Password; }
void User::setBalance(int Balance) { balance = Balance; }
void User::setSoldFilesCount(int SoldFilesCount) { soldFilesCount = SoldFilesCount; }

shared_ptr<User> User::signUp(vector<shared_ptr<User>>& users) {
	string login, password_1, password_2;
	bool isOccupied = true;
	while (isOccupied) {
		isOccupied = false;
		cout << "Введите имя пользователя: ";
		getline(cin, login);
		if (login == "") {
			cout << "Вы отменили выбор!\n";
			wait();
			return nullptr;
		}
		for (const shared_ptr<User>& user : users) {
			if (user->getLogin() == login) {
				cout << "Это имя пользователя уже занято!\n";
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
	shared_ptr<User> newUser = make_shared<User>(login, password_1);
	users.push_back(newUser);
	return newUser;
}
shared_ptr<User> User::logIn(const vector<shared_ptr<User>>& users) {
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
	for (const shared_ptr<User>& user : users) {
		if (user->getLogin() == login) {
			if (user->getIsBlocked()) {
				cout << "Этот пользователь был удалён или заблокирован!\n";
				cout << "Если хотите восстановить аккаунт, свяжитесь с администратором.\n";
				wait();
				return nullptr;
			}
			if (user->getPassword() == password) return user;
		}
	}
	cout << "Неверный логин или пароль!\n";
	wait();
	return nullptr;
}
shared_ptr<User> User::userAuthorization(vector<shared_ptr<User>>& users) {
	switch (logInOrSignUp()) {
	case 1: return logIn(users);
	case 2: return signUp(users);
	case 0: cout << "Вы отменили выбор!\n";
		wait();
		return nullptr;
	}
}

void User::changeUserLogin(vector<shared_ptr<User>>& users) {
	string new_login;
	bool isOccupied = true;
	while (isOccupied) {
		isOccupied = false;
		cout << "Введите имя пользователя: ";
		getline(cin, new_login);
		if (new_login == "") {
			cout << "Вы отменили выбор!\n";
			wait();
			return;
		}
		for (const shared_ptr<User>& user : users) {
			if (user->getLogin() == new_login) {
				cout << "Это имя пользователя уже занято!\n";
				isOccupied = true;
				break;
			}
		}
	}
	setLogin(new_login);
	cout << "Логин успешно изменён!\n";
	wait();
}
void User::changeUserPassword() {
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
bool User::topUpBalance(int funds) {
	if (funds < 0) return false;
	balance += funds;
	return true;
}
bool User::withdrawMoney(int moneyAmount) {
	if (moneyAmount < 0 || moneyAmount > balance) return false;
	balance -= moneyAmount;
	return true;
}
bool User::deleteUser() {
	int sw;
	cout << "Вы уверены, что хотите удалить этот аккаунт? Аккаунт можно будет восстановить только через администратора:\n";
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
	if (password == getPassword()) {
		setIsBlocked(true);
		cout << "Аккаунт удалён!\n";
		cout << "При необходимости, аккаунт можно восстановить через администратора\n";
		wait();
		return true;
	} else {
		cout << "Неверный пароль!\n";
		wait();
		return false;
	}
}
bool User::userProfile(vector<shared_ptr<User>>& users) {
	int sw;
	while (true) {
		system("cls");
		cout << "\t\t\t\t\tПрофиль пользователя: " << getLogin() << "\n\n";
		cout << "Логин: " << getLogin() << "\n";
		cout << "Пароль: " << getSecurePassword() << "\n";
		cout << "Баланс: " << getBalance() << "\n";
		cout << "Медиафайлов загружено: " << getUploadedFilesCount() << "\n";
		cout << "Медиафайлов куплено: " << getPurchasedFilesCount() << "\n";
		cout << "Медиафайлов продано: " << getSoldFilesCount() << "\n";
		cout << "Меню:\n";
		cout << "\t1. Изменить логин\n";
		cout << "\t2. Изменить пароль\n";
		cout << "\t3. Пополнить баланс\n";
		cout << "\t4. Снять деньги со счёта\n";
		cout << "\t5. Удалить аккаунт\n";
		cout << "\t0. Назад\n";
		cout << "Ваш выбор: ";
		while (!(cin >> sw) || sw < 0 || sw > 5 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		switch (sw) {
		case 1: changeUserLogin(users);
			break;
		case 2: changeUserPassword();
			break;
		case 3:
		{
			float funds_float;
			cout << "Введите сумму пополнения: ";
			while (!(cin >> funds_float) ||cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			cin.ignore();
			int funds = round(funds_float * 100);
			if (topUpBalance(funds)) {
				cout << "Баланс успешно пополнен на " << funds / 100.0 << " рублей!\n";
				wait();
			} else {
				cout << "Ошибка пополнения! Нельзя положить отрицательное количество средств на счёт.\n";
				wait();
			}
			break;
		}
		case 4: 
		{
			float moneyAmount_float;
			cout << "Введите количество средств, которое вы хотите вывести: ";
			while (!(cin >> moneyAmount_float) || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			cin.ignore();
			int moneyAmount = round(moneyAmount_float * 100);
			if (withdrawMoney(moneyAmount)) {
				cout << "Вы сняли с баланса " << moneyAmount / 100.0 << " рублей!\n";
				wait();
			} else {
				cout << "Ошибка снятия денег с баланса! Нельзя снять средств больше, чем есть на балансе, или отрицательное количество.\n";
				wait();
			}
			break;
		}
		case 5: if (deleteUser()) return true;
		case 0: return false;
		}
	}
}

int User::viewUploadedFiles(bool canel = false) const {
	int k = 0;
	cout << setfill('-') << "+" << setw(133) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(66) << /* 43 пробела */ "                                           Все файлы пользователя " << setw(66) << login << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(10) << "Размер, Мб" << "|" << setw(12) << "    Дата    " << "|" << setw(12) << "  Продажа   " << "|" << setw(10) << "Цена, руб." << "|" << setw(7) << "Продано" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<MediaFile> uploadedFile : uploadedFiles) {
		cout << left << "|" << setw(5) << ++k << "|" << setw(4) << uploadedFile->getId() << "|" << setw(32) << uploadedFile->getTitle() << "|" << setw(32) << uploadedFile->getAuthor() << "|" << setw(10) << uploadedFile->getFileSize() << "|" << setw(12) << uploadedFile->getUploadDate() << "|";
		if (!uploadedFile->getIsAvailableForSale()) cout << setw(12) << "Не продаётся" << "|";
		else if (uploadedFile->getLicenseType() == LicenseType::STOCK) cout << setw(12) << "    Сток    " << "|";
		else if (uploadedFile->getLicenseType() == LicenseType::EXCLUSIVE) cout << setw(12) << " Эксклюзив  " << "|";
		if (uploadedFile->getPrice() == -1) cout << setw(10) << /* 4 пробела */ "    -" << "|";
		else cout << setw(10) << uploadedFile->getPrice() << "|";
		cout << setw(7) << uploadedFile->getSoldMediaFileCount() << "|" << "\n" << right;
	}
	if (k == 0) {
		cout << left << "|" << setw(132) << "\tНет ни одного загруженного файла" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(133) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << "  0  " << "|" << setw(104) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(111) << "+" << "\n" << setfill(' ');
	}
	return k;
}
int User::filesTable(vector<shared_ptr<MediaFile>>& files, bool canel = false) const {
	int k = 0;
	cout << setfill('-') << "+" << setw(133) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(132) << /* 58 пробелов */ "                                                          Файлы в каталоге" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(10) << "Размер, Мб" << "|" << setw(12) << "    Дата    " << "|" << setw(12) << "  Продажа   " << "|" << setw(10) << "Цена, руб." << "|" << setw(7) << "Продано" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<MediaFile> file : files) {
		cout << left << "|" << setw(5) << ++k << "|" << setw(4) << file->getId() << "|" << setw(32) << file->getTitle() << "|" << setw(32) << file->getAuthor() << "|" << setw(10) << file->getFileSize() << "|" << setw(12) << file->getUploadDate() << "|";
		if (!file->getIsAvailableForSale()) cout << setw(12) << "Не продаётся" << "|";
		else if (file->getLicenseType() == LicenseType::STOCK) cout << setw(12) << "    Сток    " << "|";
		else if (file->getLicenseType() == LicenseType::EXCLUSIVE) cout << setw(12) << " Эксклюзив  " << "|";
		if (file->getPrice() == -1) cout << setw(10) << /* 4 пробела */ "    -" << "|";
		else cout << setw(10) << file->getPrice() << "|";
		cout << setw(7) << file->getSoldMediaFileCount() << "|" << "\n" << right;
	}
	if (k == 0) {
		cout << left << "|" << setw(132) << "\tКаталог пуст" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(133) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << "  0  " << "|" << setw(126) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(133) << "+" << "\n" << setfill(' ');
	}
	return k;
}
shared_ptr<MediaFile> User::saleMediaFile() {
	int sw, uploadedFilesCount = viewUploadedFiles(true);
	cout << "Выберите номер медиафайла: ";
	while (!(cin >> sw) || sw < 0 || sw > uploadedFilesCount || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		return nullptr;
	}
	if (uploadedFiles[sw - 1]->getIsAvailableForSale()) {
		cout << "Этот файл уже выставлен на продажу!\n";
		return nullptr;
	}
	if (uploadedFiles[sw - 1]->getLicenseType() == LicenseType::NULLTYPE) uploadedFiles[sw - 1] = MediaFileFabric::convertToSale(uploadedFiles[sw - 1]);
	else if (uploadedFiles[sw - 1]->getLicenseType() == LicenseType::EXCLUSIVE && uploadedFiles[sw - 1]->getSoldMediaFileCount() == 1) {
		cout << "Этот медиафайл больше нельзя продавать!\n";
		return nullptr;
	}
	return uploadedFiles[sw - 1];
}
void User::delistMediaFile() {
	vector<shared_ptr<MediaFile>> listedFiles;
	for (const shared_ptr<MediaFile>& file : uploadedFiles) {
		if (file->getOwnerId() == userId && file->getIsAvailableForSale()) {
			listedFiles.push_back(file);
		}
	}
	system("cls");
	int sw, listedFilesCount = filesTable(listedFiles, true);
	cout << "Какой медиафайл снять: ";
	while (!(cin >> sw) || sw < 0 || sw > listedFiles.size() || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		wait();
		return;
	}
	shared_ptr<MediaFile> selectedFile = listedFiles[sw - 1];
	selectedFile->setIsAvailableForSale(false);
	cout << "Файл '" << selectedFile->getTitle() << "' успешно снят с продажи.\n";
	cout << "Он остался в вашем профиле, но больше не отображается в общем каталоге.\n";
	wait();
	return;
}
void User::buyMediaFile(vector<shared_ptr<MediaFile>>& catalog, vector<shared_ptr<User>>& users, vector<shared_ptr<Purchase>>& purchases) {
	int sw, catalogFilesCount = filesTable(catalog);
	cout << left << "|" << setw(5) << "  0  " << "|" << setw(104) << "Отмена" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(111) << "+" << "\n" << setfill(' ');
	cout << "Выберите номер медиафайла: ";
	while (!(cin >> sw) || sw < 0 || sw > catalogFilesCount || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		return;
	}
	shared_ptr<MediaFile> selectedFile = catalog[sw - 1];
	if (selectedFile->getOwnerId() == userId) {
		cout << "Это ваш медиафайл!\n";
		return;
	}
	for (const shared_ptr<MediaFile>& file : purchasedFiles) {
		if (selectedFile == file) {
			cout << "Этот медиафайл у вас уже есть!\n";
			return;
		}
	}
	shared_ptr<User> owner = users[selectedFile->getOwnerId() - 1];
	int priceInCents = static_cast<int>(round(selectedFile->getPrice() * 100));
	LicenseType license = selectedFile->getLicenseType();
	if (withdrawMoney(priceInCents)) {
		owner->topUpBalance(priceInCents);
		owner->setSoldFilesCount(owner->getSoldFilesCount() + 1);
		selectedFile->buyMediaFile(userId);
		purchasedFiles.push_back(selectedFile);
		purchases.push_back(make_shared<Purchase>(userId, selectedFile->getId(), license, priceInCents));
		if (license == LicenseType::EXCLUSIVE) {
			catalog.erase(catalog.begin() + (sw - 1));
		}
		cout << "Медиафайл успешно приобретён!\n";
	} else {
		cout << "На балансе недостаточно средств!\n";
		cout << "Пополните баланс и повторите попытку!\n";
	}
}

void User::saveUsersToFile(const std::vector<std::shared_ptr<User>>& users, const filesystem::path fusersname) {
	ofstream fusers;
	fusers.open(fusersname, ios::out);
	for (const shared_ptr<User>& user : users) {
		fusers << user->getUserId() << "\t";
		fusers << user->getLogin() << "\t";
		fusers << user->getPassword() << "\t";
		fusers << user->getBalance() << "\t";
		fusers << user->getSoldFilesCount() << "\t";
		fusers << user->getIsBlocked() << "\n";
	}
	fusers.close();
}
void User::loadUsersFromFile(vector<shared_ptr<User>>& users, const filesystem::path fusersname) {
	ifstream fusers;
	int id, balance, soldFilesCount;
	string login, password;
	bool isBlocked;
	users.clear();
	fusers.open(fusersname, ios::in);
	while (fusers >> id) {
		fusers.ignore();
		getline(fusers, login, '\t');
		getline(fusers, password, '\t');
		fusers >> balance;
		fusers >> soldFilesCount;
		fusers >> isBlocked;
		fusers.ignore();
		users.push_back(make_shared<User>(id, login, password, balance, soldFilesCount, isBlocked));
	}
	fusers.close();
}