#include <iostream>
#include <fstream>
#include <filesystem>
#include <cmath>
#include <conio.h>
#include "User.h"
#include "MediaFileFabric.h"
using namespace std;

string cinPassword();
int logInOrSignUp();
void wait();

User::User(int UserId, string Login, string Password, int Balance, bool IsBlocked) : login(Login), password(Password), userId(UserId), balance(Balance), isBlocked(IsBlocked) {
	usersCount++;
}
User::User(string Login, string Password) : login(Login), password(Password), userId(++usersCount), isBlocked(false), balance(0) {}
User::User(const User& other) : login(other.login), password(other.password), userId(other.userId), isBlocked(other.isBlocked), balance(other.balance) {}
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
int User::getSoldFilesCount() const { return 0; } /* Подсчитывать количество проданных файлов */

void User::setIsBlocked(bool IsBlocked) { isBlocked = IsBlocked; }
void User::setUserId(int UserId) { userId = UserId; }
void User::setLogin(string Login) { login = Login; }
void User::setPassword(string Password) { password = Password; }
void User::setBalance(int Balance) { balance = Balance; }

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
				cout << "Если хотите попытаться вернуть аккаунт, свяжитесь с администратором.\n";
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
shared_ptr<User> User::deleteUser(shared_ptr<User>& currentUser) {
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
		return currentUser;
	}
	cout << "Введите пароль: ";
	string password = cinPassword();
	if (password == currentUser->getPassword()) {
		currentUser->setIsBlocked(true);
		cout << "Аккаунт удалён!\n";
		cout << "При необходимости, аккаунт можно восстановить через администратора\n";
		wait();
		return nullptr;
	} else {
		cout << "Неверный пароль!\n";
		wait();
		return currentUser;
	}
}
shared_ptr<User> User::userProfile(vector<shared_ptr<User>>& users, shared_ptr<User>& currentUser) {
	int sw;
	while (true) {
		system("cls");
		cout << "\t\t\t\t\tПрофиль администратора: " << getLogin() << "\n\n";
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
		case 5: currentUser = deleteUser(currentUser);
			if (!currentUser) return nullptr;
			break;
		case 0: return currentUser;
		}
	}
}

int User::viewUploadedFiles() const {
	cout << setfill('-') << "+" << setw(143) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(141) << /* 38 пробелов */ "                                      Все файлы пользователя " << login << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(13) << "+" << setw(13) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	cout << left << "|" << setw(5) << "Номер" << "|" << setw(4) << /* по 1 пробелу */ " ID " << "|" << setw(48) << /* 21 пробел */ "                     Название" << "|" << setw(48) << /* по 3 пробела */ "   Автор   " << "|" << setw(12) << "    Дата    " << "|" << setw(12) << "  Продажа   " << "|" << setw(7) << "Продано" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(13) << "+" << setw(13) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	for (int i = 0; i < getUploadedFilesCount(); i++) {
		cout << left << "|" << setw(5) << i + 1 << "|" << setw(4) << uploadedFiles[i]->getId() << "|" << setw(48) << uploadedFiles[i]->getTitle() << "|" << setw(48) << uploadedFiles[i]->getAuthor() << "|" << setw(12) << uploadedFiles[i]->getUploadDate() << "|";
		if (uploadedFiles[i]->getLicenseType() == LicenseType::STOCK) {
			cout << setw(12) << "    Сток    " << "|";
		} else if (uploadedFiles[i]->getLicenseType() == LicenseType::EXCLUSIVE) {
			cout << setw(12) << " Эксклюзив  " << "|";
		} else {
			cout << setw(12) << "Не продаётся" << "|";
		}
		cout << setw(7) << uploadedFiles[i]->getSoldMediaFileCount() << "|" << "\n" << right;
	}
	if (getUploadedFilesCount() == 0) {
		cout << left << "|" << setw(143) << "Нет ни одного загруженного файла" << "|" << "\n" << right;
		cout << setfill('-') << "+" << setw(143) << "+" << "\n" << setfill(' ');
	} else cout << setfill('-') << "+" << setw(6) << "+" << setw(5) << "+" << setw(49) << "+" << setw(49) << "+" << setw(13) << "+" << setw(13) << "+" << setw(8) << "+" << "\n" << setfill(' ');
	return getUploadedFilesCount();
}
shared_ptr<MediaFile> User::saleMediaFile() {
	int sw, uploadedFilesCount = viewUploadedFiles();
	cout << left << "|" << setw(5) << "  0  " << "|" << setw(136) << "Отмена" << "|" << "\n" << right;
	cout << setfill('-') << "+" << setw(143) << "+" << "\n" << setfill(' ');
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
	if (uploadedFiles[sw - 1]->getLicenseType() != LicenseType::NULLTYPE) {
		cout << "Этот файл уже выставлен на продажу!\n";
		return nullptr;
	}
	uploadedFiles[sw - 1] = MediaFileFabric::convertToSale(uploadedFiles[sw-1]);
	return uploadedFiles[sw - 1];
}
/* Улучшить */void User::buyMediaFile(User& user, Catalog& catalog) {
	int mediaFileId;
	cout << "Введите ID медиафайла: ";
	while (!(cin >> mediaFileId) || mediaFileId < 0 || mediaFileId > MediaFile::getMediaFileCount()) {
		cout << "Пожалуйста, введите корректные данные: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	if (mediaFileId == 0) {
		cout << "Вы отменили выбор!\n";
		return;
	}
	//MediaFile a;
	//if (balance < a.getPrice()) {

	//}
}

void User::saveUsersToFile(const std::vector<std::shared_ptr<User>>& users, const filesystem::path fusersname) {
	ofstream fusers;
	fusers.open(fusersname, ios::out);
	for (const shared_ptr<User>& user : users) {
		fusers << user->getUserId() << "\t";
		fusers << user->getLogin() << "\t";
		fusers << user->getPassword() << "\t";
		fusers << user->getBalance() << "\t";
		fusers << user->getIsBlocked() << "\n";
	}
	fusers.close();
}
void User::loadUsersFromFile(vector<shared_ptr<User>>& users, const filesystem::path fusersname) {
	ifstream fusers;
	int id, balance;
	string login, password;
	bool isBlocked;
	users.clear();
	fusers.open(fusersname, ios::in);
	while (fusers >> id) {
		fusers.ignore();
		getline(fusers, login, '\t');
		getline(fusers, password, '\t');
		fusers >> balance;
		fusers.ignore();
		fusers >> isBlocked;
		fusers.ignore();
		users.push_back(make_shared<User>(id, login, password, balance, isBlocked));
	}
	fusers.close();
}