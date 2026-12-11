/* Разработка автоматизированной системы для организации работы по купле-продаже медиафайлов */
/* Общие требования. Целью курсового проекта является проектирование объектной модели и ее программная реализация на языке C++. При разработке объектной модели
требуется определить ее составные части, установить и спроектировать корректные связи между ними. В результате выполнения проекта должна быть оформлена пояснительная
записка в соответствии со Стандартом предприятия БГУИР (https://www.bsuir.by/m/12_100229_1_185586.pdf).
Разработанный курсовой проект должен быть представлен в виде консольного приложения. В рамках работы над курсовым проектом обязательно должны быть реализованы
следующие задачи:
1) Разработать пользовательское меню, включающее следующие опции:
­	разделение ролей, авторизация пользователей, хранение пароля в зашифрованном виде;
	просмотр, добавление, редактирование и удаление записей;
­	поиск, сортировка и фильтрация записей;
­	реализация заказа (вывод данных в виде отчёта);
­	другие опции в зависимости от специфики автоматизируемой задачи.
2) Хранить исходную и итоговую информацию в текстовых или/и бинарных файлах. Для  хранения данных в оперативной памяти использовать контейнеры библиотеки С++ STL
(Standard Template Library).
3) Использовать в программе следующие программные конструкции:
­	базовые принципы объектно-ориентированного программирования (инкапсуляция, наследование, полиморфизм);
­	минимум 3 уровня наследования;
­	минимум один абстрактный класс;
­	передачу параметров по ссылке и по значению;
­	встроенные, пользовательские, дружественные, виртуальные функции;
­	пространства имён (встроенные и собственные);
­	обработку ошибок (средствами языка С++), собственные классы исключений;
­	перегрузку методов и операторов, переопределение методов;
­	шаблоны классов и методов;
­	статические методы и поля;
­	динамическое выделение памяти в пользовательских классах;
­	умные указателей (smart pointers) языка С++;
­	потоки ввода/вывода С++, перегрузку операторов ввода/вывода для пользовательских классов, контроль ошибок при работе с потоками ввода/вывода;
­	паттерны проектирования объектно-ориентированных программ.
Требования к программному обеспечению:
­	операционная система Windows 10 и выше, macOS 12 и выше;
­	интерфейс программы и данные должны быть представлены на русском или белорусском языках;
­	приложение должно запускаться без использования интегрированных средств разработки.
*/
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <queue>
#include <memory>
#include <algorithm>
#include <conio.h>
#include <windows.h>
#include "Enums.h"
#include "User.h"
#include "Admin.h"
#include "Purchase.h"
#include "MediaFileFabric.h"
using namespace std;
void wait() {
	char ch;
	cout << "Нажмите любую клавишу для продолжения...";
	ch = _getch();
}
string cinPassword() {
	string cin_password;
	char ch;
	while ((ch = _getch()) != 13) {
		if (ch == 8) {
			if (!cin_password.empty()) {
				cin_password.pop_back();
				cout << "\b \b";
			}
		} else {
			cin_password += ch;
			cout << '*';
		}
	}
	cout << "\n";
	return cin_password;
}
string getCurrentDate() {
	string date, day, month, year;
	SYSTEMTIME st;
	GetLocalTime(&st);
	day = (st.wDay < 10 ? "0" : "") + to_string(st.wDay);
	month = (st.wMonth < 10 ? "0" : "") + to_string(st.wMonth);
	year = to_string(st.wYear);
	date = day + "." + month + "." + year;
	return date;
}
string toLower(string str) {
	for (int i = 0; i < str.size(); ++i) str[i] = tolower(str[i]);
	return str;
}
static int mainMenu() {
	int sw;
	cout << "Выберите вариант входа в приложение:\n";
	cout << "\t1. Вход в систему для администратора.\n";
	cout << "\t2. Вход в систему для пользователя.\n";
	cout << "\t0. Завершение работы.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 2 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
int logInOrSignUp() {
	int sw;
	cout << "\t1. Войти.\n";
	cout << "\t2. Зарегистрироваться.\n";
	cout << "\t0. Назад.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 2 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
int mediaFileTypeMenu() {
	int sw;
	cout << "Выберите тип медиафайла:\n";
	cout << "\t1. Изображение.\n";
	cout << "\t2. Аудио.\n";
	cout << "\t3. Видео.\n";
	cout << "\t0. Отмена.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 3 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
int licenseTypeMenu() {
	int sw;
	cout << "Выберите тип лицензии по кругу лиц:\n";
	cout << "\t1. Стоковая.\n";
	cout << "\t2. Эксклюзивная.\n";
	cout << "\t0. Назад.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 2 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
static int administratorMenu(const shared_ptr<Admin>& currentAdmin) {
	int sw;
	cout << "\t\t\t\t\tАккаунт администратора: " << currentAdmin->getLogin() << "\n\n";
	cout << "Меню:\n";
	cout << "\t1. Мой профиль.\n";
	cout << "\t2. Файлы, ожидающие модерации.\n";
	cout << "\t3. Модерация файлов.\n";
	cout << "\t4. Управление пользователями.\n";
	cout << "\t0. Выход из аккаунта.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 4 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
static int userMenu(const shared_ptr<User>& currentUser) {
	int sw;
	cout << "\t\t\t\t\tАккаунт пользователя: " << currentUser->getLogin() << "\n\n";
	cout << "Меню:\n";
	cout << "\t1. Мой профиль.\n";
	cout << "\t2. Загрузить файл.\n";
	cout << "\t3. Мои файлы.\n";
	cout << "\t4. Выставить файл на продажу.\n";
	cout << "\t5. Снять файл с продажи.\n";
	cout << "\t6. Приобрести файл.\n";
	cout << "\t7. Файлы в открытом доступе.\n";
	cout << "\t0. Выход из аккаунта пользователя.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 7 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
static int userFilesMenu() {
	int sw;
	cout << "Мои файлы:\n";
	cout << "\t1. Все файлы.\n";
	cout << "\t2. Найти файлы.\n";
	cout << "\t3. Сортировать файлы.\n";
	cout << "\t4. Фильтровать файлы.\n";
	cout << "\t5. Редактировать файл.\n";
	cout << "\t6. Удалить файл.\n";
	cout << "\t0. Выход в меню.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 6 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
static int viewMenu() {
	int sw;
	cout << "Меню просмотра:\n";
	cout << "\t1. Все файлы.\n";
	cout << "\t2. Найти файлы.\n";
	cout << "\t3. Сортировать файлы.\n";
	cout << "\t4. Фильтровать файлы.\n";
	cout << "\t0. Выход в меню.\n";
	cout << "Ваш выбор: ";
	while (!(cin >> sw) || sw < 0 || sw > 4 || cin.peek() != '\n') {
		cout << "Ошибка ввода, повторите попытку: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}
	cin.ignore();
	return sw;
}
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	/* Строки со всеми файлами */
	filesystem::path directory = "C:\\AMFS";
	filesystem::path fkeyname = "C:\\AMFS\\key.dat";
	filesystem::path fadminsname = "C:\\AMFS\\admins.dat";
	filesystem::path fusersname = "C:\\AMFS\\users.dat";
	filesystem::path ffilesname = "C:\\AMFS\\files.dat";
	filesystem::path fpurchasesname = "C:\\AMFS\\purchases.dat";
	/* Создание папки с системными файлами и файлов */
	if (!(filesystem::exists(directory))) {
		filesystem::create_directory(directory);
		SetFileAttributesW(directory.c_str(), FILE_ATTRIBUTE_HIDDEN);
	}
	if (!(filesystem::exists(fkeyname))) {
		ofstream fkey;
		string key_1, key_2;
		fkey.open(fkeyname, ios::out);
		do {
			cout << "Создайте ключ доступа: ";
			key_1 = cinPassword();
			if (key_1 == "") {
				cout << "Ключ доступа не должен быть пустым!\n";
				key_2 = "key_2 != key_1";
				continue;
			}
			cout << "Повторите ключ доступа: ";
			key_2 = cinPassword();
			if (key_1 != key_2) cout << "Ключи доступа не совпадают, введите ключ доступа, который вы сможете запомнить!\n";
		} while (key_1 != key_2);
		fkey << key_1;
		cout << "Ключ доступа создан!\n";
		wait();
		fkey.close();
	}
	if (!(filesystem::exists(fadminsname))) {
		ofstream fadmins;
		fadmins.open(fadminsname, ios::out);
		fadmins.close();
	}
	if (!(filesystem::exists(fusersname))) {
		ofstream fusers;
		fusers.open(fusersname, ios::out);
		fusers.close();
	}
	if (!(filesystem::exists(ffilesname))) {
		ofstream ffiles;
		ffiles.open(ffilesname, ios::out);
		ffiles.close();
	}
	if (!(filesystem::exists(fpurchasesname))) {
		ofstream fpurchases;
		fpurchases.open(fpurchasesname, ios::out);
		fpurchases.close();
	}
	/* Все контейнеры */
	vector<shared_ptr<User>> allUsers;
	vector<shared_ptr<Admin>> allAdmins;
	vector<shared_ptr<MediaFile>> allFiles;
	vector<shared_ptr<Purchase>> allPurchases;
	queue<shared_ptr<MediaFile>> allUncheckedFiles;
	vector<shared_ptr<MediaFile>> catalog;
	/* Загрузка данных из файлов */
	Admin::loadAdminsFromFile(allAdmins, fadminsname);
	User::loadUsersFromFile(allUsers, fusersname);
	MediaFileFabric::loadMediaFilesFromFile(allUsers, allFiles, ffilesname);
	for (const shared_ptr<MediaFile>& file : allFiles) {
		if (file->getLicenseType() != LicenseType::NULLTYPE) {
			if (file->getIsAvailableForSale()) {
				if (file->getModerationStatus() == ModerationStatus::PENDING) {
					allUncheckedFiles.push(file);
				} else if (file->getModerationStatus() == ModerationStatus::APPROVED) {
					catalog.push_back(file);
				}
			}
		}
	}
	Purchase::loadPurchasesFromFile(allPurchases, allUsers, allFiles, fpurchasesname);
	/* Остальной код */
	do {
		system("cls");
		cout << "\t\tДобро пожаловать в автоматизированную систему купли-продажи медиафайлов!\n\n";
		switch (mainMenu()) {
		case 1: /* Аккаунт администратора */
		{
			shared_ptr<Admin> currentAdmin = Admin::adminAuthorization(allAdmins, fkeyname);
			while (currentAdmin) {
				system("cls");
				switch (administratorMenu(currentAdmin)) {
				case 1: /* Профиль администратора */
					if (currentAdmin->adminProfile(allAdmins, fkeyname)) currentAdmin = nullptr;
					break;
				case 2: /* Файлы, ожидающие модерации */
					Admin::uncheckedFilesTable(allUncheckedFiles);
					wait();
					break;
				case 3: /* Модерация файлов */
					currentAdmin->checkFiles(allUncheckedFiles, catalog);
					wait();
					break;
				case 4: /* Управление пользователями */
					Admin::userManagement(allUsers, fkeyname);
					break;
				case 0:	/* Выход из аккаунта администратора */
					currentAdmin = nullptr;
					cout << "Вы вышли из аккаунта!\n";
					wait();
					break;
				}
			}
			break;
		}
		case 2: /* Аккаунт пользователя */
		{
			shared_ptr<User> currentUser = User::userAuthorization(allUsers);
			while (currentUser) {
				system("cls");
				switch (userMenu(currentUser)) {
				case 1: /* Профиль пользователя */
					if (currentUser->userProfile(allUsers)) currentUser = nullptr;
					break;
				case 2: /* Загрузить файл */
				{
					shared_ptr<MediaFile> newMediaFile = MediaFileFabric::makeMediaFile(currentUser);
					if (!newMediaFile) {
						break;
					}
					allFiles.push_back(newMediaFile);
					cout << "Медиафайл создан!\n";
					wait();
					break;
				}
				case 3: /* Файлы пользователя */
				{
					bool cont = true;
					int sw;
					do {
						system("cls");
						cout << "Файлы пользователя:\n";
						cout << "\t1. Все файлы.\n";
						cout << "\t2. Загруженные файлы.\n";
						cout << "\t3. Купленные файлы.\n";
						cout << "\t0. Назад.\n";
						cout << "Ваш выбор: ";
						while (!(cin >> sw) || sw < 0 || sw > 3 || cin.peek() != '\n') {
							cout << "Ошибка ввода, повторите попытку: ";
							cin.clear();
							cin.ignore(1000, '\n');
						}
						cin.ignore();
						switch (sw) {
						case 1:
						{
							int sw1;
							bool cont1 = true;
							vector<shared_ptr<MediaFile>> files = currentUser->getUploadedFiles();
							files.insert(files.end(), currentUser->getPurchasedFiles_ref().begin(), currentUser->getPurchasedFiles_ref().end());
							do {
								system("cls");
								cout << "Все файлы пользователя:\n";
								cout << "\t1. Просмотр.\n";
								cout << "\t2. Поиск.\n";
								cout << "\t3. Сортировка.\n";
								cout << "\t4. Фильтрация.\n";
								cout << "\t0. Назад.\n";
								cout << "Ваш выбор: ";
								while (!(cin >> sw1) || sw1 < 0 || sw1 > 4 || cin.peek() != '\n') {
									cout << "Ошибка ввода, повторите попытку: ";
									cin.clear();
									cin.ignore(1000, '\n');
								}
								cin.ignore();
								switch (sw1) {
								case 1: 
								{
									currentUser->filesTable(files);
									wait();
									break;
								}
								case 2: 
								{
									currentUser->searchFiles(files);
									wait();
									break;
								}
								case 3: 
								{
									currentUser->sortFiles(files);
									wait();
									break;
								}
								case 4: 
								{
									currentUser->filterFiles(files);
									wait();
									break;
								}
								case 0: cont1 = false;
									break;
								}
							} while (cont1);
							break;
						}
						case 2:
						{
							int sw1;
							bool cont1 = true;
							do {
								system("cls");
								cout << "Загруженные файлы пользователя:\n";
								cout << "\t1. Просмотр.\n";
								cout << "\t2. Поиск.\n";
								cout << "\t3. Сортировка.\n";
								cout << "\t4. Фильтрация.\n";
								cout << "\t5. Редактирование.\n";
								cout << "\t6. Удаление.\n";
								cout << "\t0. Назад.\n";
								cout << "Ваш выбор: ";
								while (!(cin >> sw1) || sw1 < 0 || sw1 > 6 || cin.peek() != '\n') {
									cout << "Ошибка ввода, повторите попытку: ";
									cin.clear();
									cin.ignore(1000, '\n');
								}
								cin.ignore();
								switch (sw1) {
								case 1:
								{
									currentUser->filesTable(currentUser->getUploadedFiles_ref());
									wait();
									break;
								}
								case 2:
								{
									currentUser->searchFiles(currentUser->getUploadedFiles_ref());
									wait();
									break;
								}
								case 3:
								{
									currentUser->sortFiles(currentUser->getUploadedFiles_ref());
									wait();
									break;
								}
								case 4:
								{
									currentUser->filterFiles(currentUser->getUploadedFiles_ref());
									wait();
									break;
								}
								case 5:
								{
									currentUser->editMediaFile();
									wait();
									break;
								}
								case 6:
								{
									currentUser->deleteUploadedFile();
									wait();
									break;
								}
								case 0: cont1 = false;
									break;
								}
							} while (cont1);
							break;
						}
						case 3:
						{
							int sw1;
							bool cont1 = true;
							do {
								system("cls");
								cout << "Купленные файлы пользователя:\n";
								cout << "\t1. Просмотр.\n";
								cout << "\t2. Поиск.\n";
								cout << "\t3. Сортировка.\n";
								cout << "\t4. Фильтрация.\n";
								cout << "\t5. Удаление.\n";
								cout << "\t0. Назад.\n";
								cout << "Ваш выбор: ";
								while (!(cin >> sw1) || sw1 < 0 || sw1 > 5 || cin.peek() != '\n') {
									cout << "Ошибка ввода, повторите попытку: ";
									cin.clear();
									cin.ignore(1000, '\n');
								}
								cin.ignore();
								switch (sw1) {
								case 1:
								{
									currentUser->filesTable(currentUser->getPurchasedFiles_ref());
									wait();
									break;
								}
								case 2:
								{
									currentUser->searchFiles(currentUser->getPurchasedFiles_ref());
									wait();
									break;
								}
								case 3:
								{
									currentUser->sortFiles(currentUser->getPurchasedFiles_ref());
									wait();
									break;
								}
								case 4:
								{
									currentUser->filterFiles(currentUser->getPurchasedFiles_ref());
									wait();
									break;
								}
								case 5:
								{
									currentUser->deletePurchasedFile(allPurchases);
									wait();
									break;
								}
								case 0: cont1 = false;
									break;
								}
							} while (cont1);
							break;
						}
						case 0: cont = false;
							break;
						}
					} while (cont);
					break;
				}
				case 4: /* Выставить файл на продажу */
				{
					shared_ptr<MediaFile> file = currentUser->saleMediaFile();
					if (file) {
						allUncheckedFiles.push(file);
						allFiles[file->getId() - 1] = file;
					}
					wait();
					break;
				}
				case 5: /* Снять файл с продажи */
					currentUser->delistMediaFile();
					wait();
					break;
				case 6: /* Приобрести файл */
					try {
						currentUser->buyMediaFile(catalog, allUsers, allPurchases);
					} catch (const InsufficientFundsException& e) {
						cout << "Ошибка операции: " << e.what() << "\n";
						cout << "Пожалуйста, пополните баланс в профиле перед покупкой.\n";
					} 
					wait();
					break;
				case 7: /* Файлы в открытом доступе */
				{
					int sw1;
					bool cont1 = true;
					do {
						system("cls");
						cout << "Каталог файлов:\n";
						cout << "\t1. Просмотр.\n";
						cout << "\t2. Поиск.\n";
						cout << "\t3. Сортировка.\n";
						cout << "\t4. Фильтрация.\n";
						cout << "\t0. Назад.\n";
						cout << "Ваш выбор: ";
						while (!(cin >> sw1) || sw1 < 0 || sw1 > 4 || cin.peek() != '\n') {
							cout << "Ошибка ввода, повторите попытку: ";
							cin.clear();
							cin.ignore(1000, '\n');
						}
						cin.ignore();
						switch (sw1) {
						case 1:
						{
							currentUser->filesTable(catalog);
							wait();
							break;
						}
						case 2:
						{
							currentUser->searchFiles(catalog);
							wait();
							break;
						}
						case 3:
						{
							currentUser->sortFiles(catalog);
							wait();
							break;
						}
						case 4:
						{
							currentUser->filterFiles(catalog);
							wait();
							break;
						}
						case 0: cont1 = false;
							break;
						}
					} while (cont1);
					break;
				}
				case 0:	/* Выход из аккаунта пользователя */
					currentUser = nullptr;
					cout << "Вы вышли из аккаунта!\n";
					wait();
					break;
				}
			}
			break;
		}
		case 0: /* Завершение программы */
			cout << "\tВыход из системы...\n";
			/* Сохранение всех файлов */
			Admin::saveAdminsToFile(allAdmins, fadminsname);
			User::saveUsersToFile(allUsers, fusersname);
			MediaFileFabric::saveMediaFilesToFile(allFiles, ffilesname);
			Purchase::savePurchasesToFile(allPurchases, fpurchasesname);
			cout << "Программа завершена!\n";
			return 0;
		}
	} while (true);
}