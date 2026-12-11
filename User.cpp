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
string toLower(string str);
string getCurrentDate();
bool compareDates(const string& date1, const string& date2) {
	int day1 = stoi(date1.substr(0, 2));
	int month1 = stoi(date1.substr(3, 2));
	int year1 = stoi(date1.substr(6, 4));

	int day2 = stoi(date2.substr(0, 2));
	int month2 = stoi(date2.substr(3, 2));
	int year2 = stoi(date2.substr(6, 4));

	if (year1 != year2) return (year1 < year2) ? false : true;
	if (month1 != month2) return (month1 < month2) ? false : true;
	if (day1 != day2) return (day1 < day2) ? false : true;
	return true;
}
bool isDateValid(string& date) {
	if (date.size() != 10 || date[2] != '.' || date[5] != '.') return false;
	if (!isdigit(date[0]) || !isdigit(date[1]) || !isdigit(date[3]) || !isdigit(date[4]) || !isdigit(date[6]) || !isdigit(date[7]) || !isdigit(date[8]) || !isdigit(date[9])) return false;
	int day = stoi(date.substr(0, 2));
	int month = stoi(date.substr(3, 5));
	int year = stoi(date.substr(7, 10));
	if (day < 1 || day > 31 || month < 1 ||  month > 12) return false;
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) return false;
	if (month == 2 && day > 29) return false;
	if (month == 2 && year % 4 != 0 && day > 28) return false;
	if (compareDates(date, getCurrentDate())) return false;
	return true;
}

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
vector<shared_ptr<MediaFile>> User::getPurchasedFiles() { return purchasedFiles; }
int User::getPurchasedFilesCount() const { return purchasedFiles.size(); }
vector<shared_ptr<MediaFile>>& User::getUploadedFiles_ref() { return uploadedFiles; }
vector<shared_ptr<MediaFile>> User::getUploadedFiles() { return uploadedFiles; }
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
	if (moneyAmount < 0 || moneyAmount > balance) throw InsufficientFundsException("Недостаточно средств на балансе для выполнения операции!");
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
		cout << "ID: " << getUserId() << "\n";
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

int User::viewUploadedFiles(bool canel) const {
	int k = 0;
	cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(72) << /* 49 пробелов */ "                                                 Все файлы пользователя " << setw(72) << login << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(11) << /* 4 пробела */ "    Тип" << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(10) << "Размер, Мб" << "|" << setw(12) << "    Дата    " << "|" << setw(12) << "  Продажа   " << "|" << setw(10) << "Цена, руб." << "|" << setw(7) << "Продано" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<MediaFile> uploadedFile : uploadedFiles) {
		cout << left << "|" << setw(5) << ++k << "|" << setw(4) << uploadedFile->getId() << "|";
		if (uploadedFile->getMediaType() == MediaType::IMAGE) cout << setw(11) << "Изображение" << "|";
		else if (uploadedFile->getMediaType() == MediaType::AUDIO) cout << setw(11) << /* 3 пробела */ "   Аудио" << "|";
		else if (uploadedFile->getMediaType() == MediaType::VIDEO) cout << setw(11) << /* 3 пробела */ "   Видео" << "|";
		cout << setw(32) << uploadedFile->getTitle() << "|" << setw(32) << uploadedFile->getAuthor() << "|" << setw(10) << uploadedFile->getFileSize() << "|" << setw(12) << uploadedFile->getUploadDate() << "|";
		if (!uploadedFile->getIsAvailableForSale()) cout << setw(12) << "Не продаётся" << "|";
		else if (uploadedFile->getLicenseType() == LicenseType::STOCK) cout << setw(12) << "    Сток    " << "|";
		else if (uploadedFile->getLicenseType() == LicenseType::EXCLUSIVE) cout << setw(12) << " Эксклюзив  " << "|";
		if (uploadedFile->getPrice() == -1) cout << setw(10) << /* 4 пробела */ "    -" << "|";
		else cout << setw(10) << uploadedFile->getPrice() << "|";
		cout << setw(7) << uploadedFile->getSoldMediaFileCount() << "|" << "\n" << right;
	}
	if (k == 0) {
		cout << left << "|" << setw(144) << "Каталог пуст" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << "  0  " << "|" << setw(138) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
	}
	return k;
}
int User::filesTable(vector<shared_ptr<MediaFile>>& files, bool canel) const {
	int k = 0;
	cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(144) << /* 64 пробела */ "                                                                Файлы в каталоге" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(11) << /* 4 пробела */ "    Тип" << "|" << setw(32) << /* 12 пробелов */ "            Название" << "|" << setw(32) << /* 13 пробелов */ "             Автор" << "|" << setw(10) << "Размер, Мб" << "|" << setw(12) << "    Дата    " << "|" << setw(12) << "  Продажа   " << "|" << setw(10) << "Цена, руб." << "|" << setw(7) << "Продано" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (shared_ptr<MediaFile> file : files) {
		cout << left << "|" << setw(5) << ++k << "|" << setw(4) << file->getId() << "|";
		if (file->getMediaType() == MediaType::IMAGE) cout << setw(11) << "Изображение" << "|";
		else if (file->getMediaType() == MediaType::AUDIO) cout << setw(11) << /* 3 пробела */ "   Аудио" << "|";
		else if (file->getMediaType() == MediaType::VIDEO) cout << setw(11) << /* 3 пробела */ "   Видео" << "|";
		cout << setw(32) << file->getTitle() << "|" << setw(32) << file->getAuthor() << "|" << setw(10) << file->getFileSize() << "|" << setw(12) << file->getUploadDate() << "|";
		if (!file->getIsAvailableForSale()) cout << setw(12) << "Не продаётся" << "|";
		else if (file->getLicenseType() == LicenseType::STOCK) cout << setw(12) << "    Сток    " << "|";
		else if (file->getLicenseType() == LicenseType::EXCLUSIVE) cout << setw(12) << " Эксклюзив  " << "|";
		if (file->getPrice() == -1) cout << setw(10) << /* 4 пробела */ "    -" << "|";
		else cout << setw(10) << file->getPrice() << "|";
		cout << setw(7) << file->getSoldMediaFileCount() << "|" << "\n" << right;
	}
	if (k == 0) {
		cout << left << "|" << setw(144) << "Каталог пуст" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(12) << "+" << setw(33) << "+" << setw(33) << "+" << setw(11) << "+" << setw(13) << "+" << setw(13) << "+" << setw(11) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	if (canel) {
		cout << left << "|" << setw(5) << "  0  " << "|" << setw(138) << "Отмена" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(145) << "+" << "\n" << setfill(' ');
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
	} else uploadedFiles[sw - 1]->setIsAvailableForSale(true);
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
		return;
	}
	shared_ptr<MediaFile> selectedFile = listedFiles[sw - 1];
	selectedFile->setIsAvailableForSale(false);
	cout << "Файл снят с продажи.\n";
	cout << "Он остался в вашем профиле, но больше не отображается в общем каталоге.\n";
	return;
}
void User::buyMediaFile(vector<shared_ptr<MediaFile>>& catalog, vector<shared_ptr<User>>& users, vector<shared_ptr<Purchase>>& purchases) {
	int sw, catalogFilesCount = filesTable(catalog, true);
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
		if (license == LicenseType::EXCLUSIVE) catalog.erase(catalog.begin() + (sw - 1));
		cout << "Вы приобрели медиафайл!\n";
		selectedFile->informationToCheck();
	}
}

void User::editMediaFile() {
	vector<shared_ptr<MediaFile>> editableFiles;
	for (const shared_ptr<MediaFile>& file : uploadedFiles) if (!file->getIsAvailableForSale()) editableFiles.push_back(file);
	system("cls");
	int sw, filesCount = filesTable(editableFiles, true);
	cout << "Выберите номер медиафайла для редактирования: ";
	while (!(cin >> sw) || sw < 0 || sw > editableFiles.size() || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (sw == 0) {
		cout << "Вы отменили выбор!\n";
		return;
	}
	shared_ptr<MediaFile> selectedFile = editableFiles[sw - 1];
	system("cls");
	cout << "Редактирование файла: " << selectedFile->getTitle() << "\n\n";
	int fieldChoice;
	if (auto imageFile = dynamic_pointer_cast<ImageFile>(selectedFile)) {
		cout << "Какое поле вы хотите изменить?\n";
		cout << "\t1. Название\n";
		cout << "\t2. Автор\n";
		cout << "\t3. Ширина (px)\n";
		cout << "\t4. Высота (px)\n";
		cout << "\t5. Цветовая модель\n";
		cout << "\t0. Отмена\n";
		cout << "Ваш выбор: ";
		while (!(cin >> fieldChoice) || fieldChoice < 0 || fieldChoice > 5 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		if (fieldChoice == 0) return;
		switch (fieldChoice) {
		case 1:
		{
			string newTitle;
			cout << "Введите новое название: ";
			do {
				getline(cin, newTitle);
				if (newTitle == "") cout << "Название не может быть пустым!\n";
			} while (newTitle == "");
			imageFile->setTitle(newTitle);
			imageFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 2:
		{
			string newAuthor;
			cout << "Введите новое имя автора: ";
			do {
				getline(cin, newAuthor);
				if (newAuthor == "") cout << "Имя автора не может быть пустым!\n";
			} while (newAuthor == "");
			imageFile->setAuthor(newAuthor);
			imageFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 3:
		{
			int newWidth;
			cout << "Введите новую ширину (px): ";
			while (!(cin >> newWidth) || newWidth <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			imageFile->setWidth(newWidth);
			int colorModelInt = (imageFile->getColorModel() == ColorModel::CMYK) ? 4 : 3;
			imageFile->setFileSize(newWidth * imageFile->getHeight() * colorModelInt);
			imageFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 4:
		{
			int newHeight;
			cout << "Введите новую высоту (px): ";
			while (!(cin >> newHeight) || newHeight <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			imageFile->setHeight(newHeight);
			int colorModelInt = (imageFile->getColorModel() == ColorModel::CMYK) ? 4 : 3;
			imageFile->setFileSize(imageFile->getWidth() * newHeight * colorModelInt);
			imageFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 5:
		{
			int colorModelInt;
			cout << "Выберите новую цветовую модель:\n";
			cout << "\t1. RGB\n";
			cout << "\t2. CMYK\n";
			cout << "\t3. HSB/HSV\n";
			cout << "Ваш выбор: ";
			while (!(cin >> colorModelInt) || colorModelInt < 1 || colorModelInt > 3 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			ColorModel newColorModel;
			switch (colorModelInt) {
			case 1: newColorModel = ColorModel::RGB; break;
			case 2: newColorModel = ColorModel::CMYK; break;
			case 3: newColorModel = ColorModel::HSBHSV; break;
			}
			imageFile->setColorModel(newColorModel);
			int multiplier = (colorModelInt == 1) ? 3 : (colorModelInt == 2) ? 4 : 3;
			imageFile->setFileSize(imageFile->getWidth() * imageFile->getHeight() * multiplier);
			imageFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		}
	} else if (auto audioFile = dynamic_pointer_cast<AudioFile>(selectedFile)) {
		cout << "Какое поле вы хотите изменить?\n";
		cout << "\t1. Название\n";
		cout << "\t2. Автор\n";
		cout << "\t3. Длительность (сек)\n";
		cout << "\t4. Битрейт (кбит/с)\n";
		cout << "\t5. Жанр\n";
		cout << "\t0. Отмена\n";
		cout << "Ваш выбор: ";
		while (!(cin >> fieldChoice) || fieldChoice < 0 || fieldChoice > 5 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		if (fieldChoice == 0) return;
		switch (fieldChoice) {
		case 1:
		{
			string newTitle;
			cout << "Введите новое название: ";
			do {
				getline(cin, newTitle);
				if (newTitle == "") cout << "Название не может быть пустым!\n";
			} while (newTitle == "");
			audioFile->setTitle(newTitle);
			audioFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 2:
		{
			string newAuthor;
			cout << "Введите новое имя автора: ";
			do {
				getline(cin, newAuthor);
				if (newAuthor == "") cout << "Имя автора не может быть пустым!\n";
			} while (newAuthor == "");
			audioFile->setAuthor(newAuthor);
			audioFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 3:
		{
			int newDuration;
			cout << "Введите новую длительность (сек): ";
			while (!(cin >> newDuration) || newDuration <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			audioFile->setDuration(newDuration);
			audioFile->setFileSize(newDuration * audioFile->getBitrate());
			audioFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 4:
		{
			int newBitrate;
			cout << "Введите новый битрейт (кбит/с): ";
			while (!(cin >> newBitrate) || newBitrate <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			audioFile->setBitrate(newBitrate);
			audioFile->setFileSize(audioFile->getDuration() * newBitrate);
			audioFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 5:
		{
			string newGenre;
			cout << "Введите новый жанр: ";
			do {
				getline(cin, newGenre);
				if (newGenre == "") cout << "Жанр не может быть пустым!\n";
			} while (newGenre == "");
			audioFile->setGenre(newGenre);
			audioFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		}
	} else if (auto videoFile = dynamic_pointer_cast<VideoFile>(selectedFile)) {
		cout << "Какое поле вы хотите изменить?\n";
		cout << "\t1. Название\n";
		cout << "\t2. Автор\n";
		cout << "\t3. Длительность (сек)\n";
		cout << "\t4. Ширина (px)\n";
		cout << "\t5. Высота (px)\n";
		cout << "\t0. Отмена\n";
		cout << "Ваш выбор: ";
		while (!(cin >> fieldChoice) || fieldChoice < 0 || fieldChoice > 5 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		if (fieldChoice == 0) return;
		switch (fieldChoice) {
		case 1:
		{
			string newTitle;
			cout << "Введите новое название: ";
			do {
				getline(cin, newTitle);
				if (newTitle == "") cout << "Название не может быть пустым!\n";
			} while (newTitle == "");
			videoFile->setTitle(newTitle);
			videoFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 2:
		{
			string newAuthor;
			cout << "Введите новое имя автора: ";
			do {
				getline(cin, newAuthor);
				if (newAuthor == "") cout << "Имя автора не может быть пустым!\n";
			} while (newAuthor == "");
			videoFile->setAuthor(newAuthor);
			videoFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 3:
		{
			int newDuration;
			cout << "Введите новую длительность (сек): ";
			while (!(cin >> newDuration) || newDuration <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			videoFile->setDuration(newDuration);
			videoFile->setFileSize(videoFile->getWidth() * videoFile->getHeight() * newDuration);
			videoFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 4:
		{
			int newWidth;
			cout << "Введите новую ширину (px): ";
			while (!(cin >> newWidth) || newWidth <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			videoFile->setWidth(newWidth);
			videoFile->setFileSize(newWidth * videoFile->getHeight() * videoFile->getDuration());
			videoFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		case 5:
		{
			int newHeight;
			cout << "Введите новую высоту (px): ";
			while (!(cin >> newHeight) || newHeight <= 0 || cin.peek() != '\n') {
				cout << "Ошибка ввода, повторите попытку: ";
				cin.clear();
				cin.ignore(1000, '\n');
			}
			videoFile->setHeight(newHeight);
			videoFile->setFileSize(videoFile->getWidth() * newHeight * videoFile->getDuration());
			videoFile->setModerationStatus(ModerationStatus::NULLSTATUS);
			break;
		}
		}
	}
	cout << "Поле успешно изменено!\n";
}
void User::deleteUploadedFile() {
	vector<shared_ptr<MediaFile>> deletableFiles;
	for (const shared_ptr<MediaFile>& file : uploadedFiles) if (!file->getIsAvailableForSale()) deletableFiles.push_back(file);
	system("cls");
	int choice, filesCount = filesTable(deletableFiles);
	cout << "Выберите номер файла для удаления: ";
	while (!(cin >> choice) || choice < 0 || choice > deletableFiles.size() || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (choice == 0) return;
	shared_ptr<MediaFile> selectedFile = deletableFiles[choice - 1];
	cout << "Вы уверены, что хотите удалить файл '" << selectedFile->getTitle() << "'?\n";
	cout << "Файл останется у покупателей, но будет удалён из вашего профиля.\n";
	cout << "\t1. Да, удалить\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	int confirm;
	while (!(cin >> confirm) || confirm < 0 || confirm > 1 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (confirm == 0) return;
	selectedFile->setOwnerId(0);
	for (int i = 0; i < uploadedFiles.size(); ++i) {
		if (uploadedFiles[i] == selectedFile) {
			uploadedFiles.erase(uploadedFiles.begin() + i);
			break;
		}
	}
	cout << "Файл удалён!\n";
}
void User::deletePurchasedFile(vector<shared_ptr<Purchase>>& allPurchases) {
	if (purchasedFiles.empty()) {
		cout << "У вас нет купленных файлов!\n";
		return;
	}
	system("cls");
	int choice, filesCount = filesTable(purchasedFiles, true);
	cout << "Выберите номер купленного файла для удаления: ";
	while (!(cin >> choice) || choice < 0 || choice > purchasedFiles.size() || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (choice == 0) return;
	shared_ptr<MediaFile> selectedFile = purchasedFiles[choice - 1];
	int mediaId = selectedFile->getId();
	cout << "Вы уверены, что хотите удалить файл '" << selectedFile->getTitle() << "' из купленных?\n";
	cout << "\t1. Да, удалить\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	int confirm;
	while (!(cin >> confirm) || confirm < 0 || confirm > 1 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (confirm == 0) return;
	for (int i = 0; i < purchasedFiles.size(); ++i) {
		if (purchasedFiles[i] == selectedFile) {
			purchasedFiles.erase(purchasedFiles.begin() + i);
			break;
		}
	}
	for (int i = 0; i < allPurchases.size(); ++i) {
		if (allPurchases[i]->getUserId() == this->userId &&
			allPurchases[i]->getMediaId() == mediaId) {
			allPurchases.erase(allPurchases.begin() + i);
			break;
		}
	}
	cout << "Файл удалён из купленных!\n";
}
void User::searchFiles(const vector<shared_ptr<MediaFile>>& files) {
	vector<shared_ptr<MediaFile>> results;
	if (files.empty()) {
		cout << "Нет файлов для поиска!\n";
		return;
	}
	int searchType;
	system("cls");
	cout << "По какому полю выполнить поиск?\n";
	cout << "\t1. По названию\n";
	cout << "\t2. По автору\n";
	cout << "\t3. По дате загрузки\n";
	cout << "\t4. По ID\n";
	cout << "\t5. По типу файла\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	while (!(cin >> searchType) || searchType < 0 || searchType > 5 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (searchType == 0) return;
	switch (searchType) {
	case 1:
	{
		string query;
		cout << "Введите название (или его часть): ";
		getline(cin, query);
		string queryLower = toLower(query);
		for (int i = 0; i < files.size(); ++i) {
			string titleLower = toLower(files[i]->getTitle());
			if (titleLower.find(queryLower) != string::npos) results.push_back(files[i]);
		}
		break;
	}
	case 2:
	{
		string query;
		cout << "Введите имя автора (или его часть): ";
		getline(cin, query);
		string queryLower = toLower(query);
		for (int i = 0; i < files.size(); ++i) {
			string authorLower = toLower(files[i]->getAuthor());
			if (authorLower.find(queryLower) != string::npos) results.push_back(files[i]);
		}
		break;
	}
	case 3:
	{
		string query;
		cout << "Введите дату загрузки (ДД.ММ.ГГГГ): ";
		getline(cin, query);
		if (!isDateValid(query)) {
			cout << "Неверный формат даты!\n";
			break;
		}
		for (int i = 0; i < files.size(); ++i) if (files[i]->getUploadDate() == query) results.push_back(files[i]);
		break;
	}
	case 4:
	{
		int queryId;
		cout << "Введите ID файла: ";
		while (!(cin >> queryId) || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		for (int i = 0; i < files.size(); ++i) if (files[i]->getId() == queryId) results.push_back(files[i]);
		break;
	}
	case 5:
	{
		int typeChoice;
		cout << "Выберите тип файла:\n";
		cout << "\t1. Изображение\n";
		cout << "\t2. Аудио\n";
		cout << "\t3. Видео\n";
		cout << "Ваш выбор: ";
		while (!(cin >> typeChoice) || typeChoice < 1 || typeChoice > 3 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		MediaType targetType;
		switch (typeChoice) {
		case 1: targetType = MediaType::IMAGE; break;
		case 2: targetType = MediaType::AUDIO; break;
		case 3: targetType = MediaType::VIDEO; break;
		}
		for (int i = 0; i < files.size(); ++i) if (files[i]->getMediaType() == targetType) results.push_back(files[i]);
		break;
	}
	}
	system("cls");
	if (results.empty()) cout << "По вашему запросу ничего не найдено.\n";
	else filesTable(results);
	return;
}
void User::sortFiles(const vector<shared_ptr<MediaFile>>& files) {
	if (files.empty()) {
		cout << "Нет файлов для сортировки!\n";
		return;
	}
	vector<shared_ptr<MediaFile>> sortedFiles = files;
	int sortField;
	system("cls");
	cout << "По какому полю выполнить сортировку?\n";
	cout << "\t1. По названию\n";
	cout << "\t2. По автору\n";
	cout << "\t3. По дате загрузки\n";
	cout << "\t4. По размеру файла\n";
	cout << "\t5. По цене\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sortField) || sortField < 0 || sortField > 5 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (sortField == 0) return;
	int direction;
	system("cls");
	cout << "Выберите направление сортировки:\n";
	cout << "\t1. По возрастанию\n";
	cout << "\t2. По убыванию\n";
	cout << "Ваш выбор: ";
	while (!(cin >> direction) || direction < 1 || direction > 2 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	switch (sortField) {
	case 1:
	{
		if (direction == 1) sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return toLower(a->getTitle()) < toLower(b->getTitle()); });
		else sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return toLower(a->getTitle()) > toLower(b->getTitle()); });
		break;
	}
	case 2:
	{
		if (direction == 1) sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return toLower(a->getAuthor()) < toLower(b->getAuthor()); });
		else sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return toLower(a->getAuthor()) > toLower(b->getAuthor()); });
		break;
	}
	case 3:
	{
		if (direction == 1) sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return !compareDates(a->getUploadDate(), b->getUploadDate()); });
		else sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return compareDates(a->getUploadDate(), b->getUploadDate()); });
		break;
	}
	case 4:
	{
		if (direction == 1) sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return a->getFileSize() < b->getFileSize(); });
		else sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return a->getFileSize() > b->getFileSize(); });
		break;
	}
	case 5:
	{
		if (direction == 1) sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return a->getPrice() < b->getPrice(); });
		else sort(sortedFiles.begin(), sortedFiles.end(), [](const shared_ptr<MediaFile>& a, const shared_ptr<MediaFile>& b) { return a->getPrice() > b->getPrice(); });
		break;
	}
	}
	system("cls");
	filesTable(sortedFiles);
	return;
}
void User::filterFiles(const vector<shared_ptr<MediaFile>>& files) {
	if (files.empty()) {
		cout << "Нет файлов для сортировки!\n";
		return;
	}
	int filterType;
	system("cls");
	cout << "По какому критерию выполнить фильтрацию?\n";
	cout << "\t1. По цене (не выше указанной)\n";
	cout << "\t2. По размеру файла (не выше указанного)\n";
	cout << "\t3. По дате загрузки (не старше указанной)\n";
	cout << "\t0. Отмена\n";
	cout << "Ваш выбор: ";
	while (!(cin >> filterType) || filterType < 0 || filterType > 3 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	if (filterType == 0) return;
	vector<shared_ptr<MediaFile>> filteredFiles;
	switch (filterType) {
	case 1:
	{
		float maxPrice;
		cout << "Введите максимальную цену: ";
		while (!(cin >> maxPrice) || maxPrice < 0 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		copy_if(files.begin(), files.end(), back_inserter(filteredFiles), [maxPrice](const shared_ptr<MediaFile>& file) { return file->getPrice() <= maxPrice; });
		break;
	}
	case 2:
	{
		int maxSize;
		cout << "Введите максимальный размер файла (в байтах): ";
		while (!(cin >> maxSize) || maxSize <= 0 || cin.peek() != '\n') {
			cout << "Ошибка ввода, повторите попытку: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
		cin.ignore();
		copy_if(files.begin(), files.end(), back_inserter(filteredFiles), [maxSize](const shared_ptr<MediaFile>& file) { return file->getFileSize() <= maxSize; });
		break;
	}
	case 3:
	{
		string maxDate;
		cout << "Введите максимальную дату загрузки (ДД.ММ.ГГГГ): ";
		getline(cin, maxDate);
		if (!isDateValid(maxDate)) {
			cout << "Неверный формат даты!\n";
			break;
		}
		copy_if(files.begin(), files.end(), back_inserter(filteredFiles), [maxDate](const shared_ptr<MediaFile>& file) { return compareDates(file->getUploadDate(), maxDate); });
		break;
	}
	}
	system("cls");
	if (filteredFiles.empty()) cout << "По вашему запросу ничего не найдено.\n";
	else filesTable(filteredFiles);
	return;
}

void User::saveUsersToFile(const std::vector<std::shared_ptr<User>>& users, const filesystem::path fusersname) {
	ofstream fusers;
	fusers.open(fusersname, ios::out);
	for (const shared_ptr<User>& user : users) {
		fusers << user->getUserId() << "\t";
		fusers << user->getLogin() << "\t";
		fusers << user->getPassword() << "\t";
		fusers << user->getBalance() * 100 << "\t";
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