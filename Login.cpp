#include "Login.h"
#include "Wallet.h"
#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
void ReadWhoWeAre() {
	std::cout << "\n";
	std::cout << "==============================================" << std::endl;
	std::cout << "        SYSTEM IDENTITY VERIFICATION          " << std::endl;
	std::cout << "==============================================" << std::endl;
	std::cout << " DEVELOPER    : Dostinyo (Eren)" << std::endl;
	std::cout << " TITLE        : Lead Software Engineer" << std::endl;
	std::cout << " ORGANIZATION : ESOGU Computer Engineering" << std::endl;
	std::cout << " PROJECT      : C++ High-Performance Exchange" <<std:: endl;
	std::cout << " VERSION      : v1.0.0 (Alpha Build)" << std::endl;
	std::cout << " LOCATION     : Eskisehir, Turkiye" << std::endl;
	std::cout << "----------------------------------------------" <<std:: endl;
	std::cout << " SYSTEM STATUS: ONLINE & READY" << std::endl;
	std::cout << " MISSION      : Building the future of finance." << std::endl;
	std::cout << "==============================================" << std::endl;
	std::cout << "\n";
	system("pause");
}

short int MainMenüForUser() {
	std::cout << "----WELCOME TO TEX----" << std::endl;
	std::cout << "TO LOG IN 1" << std::endl;
	std::cout << "TO SIGN IN 2" << std::endl;
	std::cout << "TO READ WHO WE ARE 3" << std::endl;
	std::cout << "TO QUIT 0" << std::endl;
	std::cout << "You entered : ";
	
	int secenek = 0;
	
	std::cin >> secenek;
	
	if (secenek < 0 || secenek>3) {
		system("cls");
		std::cout << "You entered wrong number. Please try again !" << std::endl;
		return MainMenüForUser();
	}
	
	system("cls");
	
	return secenek;
}
unsigned long long int User::getTC() {
	return User::TC;
}
unsigned long long int User::getHash() {
	return User::PasswordHash;
}
unsigned long long int User::Encrypter(std::string TempPassword) {
	unsigned long long int hash = 5381;

	for (int i = 0; TempPassword.size() > i; i++) {
		char c = TempPassword[i];
		hash += ((hash << 5) + hash) + c;
	}
	return hash;
}
void User::UserLogSave(unsigned long long int savedTc, unsigned long long int savedHash, Wallet UserW)
{
	time_t a = time(0);
	char timeBuffer[30];

	ctime_s(timeBuffer, sizeof(timeBuffer), &a);

	std::ofstream Log("log_data\\Log.txt", std::ios::app);

	if (bool(Log) == true) {
		Log << "************************************" << std::endl;
		Log << "Date : " << timeBuffer << std::endl;
		Log << "User Tc : " << savedTc << std::endl;
		Log << "User Password Hash : " << savedHash << std::endl;
		Log << "Amont Of BTC : " << UserW.MyCoins[0].amount << std::endl;
		Log << "Amount Of ETH : " << UserW.MyCoins[1].amount << std::endl;
		Log << "Amount Of SOL : " << UserW.MyCoins[2].amount << std::endl;
		Log << "Amount Of TRX : " << UserW.MyCoins[3].amount << std::endl;
		Log << "Amount of AVAX : " << UserW.MyCoins[4].amount << std::endl;
		Log.close();
	}
	else {
		std::cout << "User saver function's Log file was not opened" << std::endl;
		return;
	}
}
void User::UserDataSave(unsigned long long int savedTc, unsigned long long int savedHash, Wallet UserW)
{
	std::ofstream Data("log_data\\UserData.txt", std::ios::app);

	if (bool(Data) == true) {
		Data << savedTc << "," << savedHash <<
		","<<UserW.getAmountOfUSDT() << ","<<UserW.MyCoins[0].amount << ","<< UserW.MyCoins[1].amount << ","<<
			UserW.MyCoins[2].amount <<"," << UserW.MyCoins[3].amount << ","<< UserW.MyCoins[4].amount <<std::endl;
		Data.close();
	}
	else {
		std::cout << "In UserDataSave funciton, UserData.txt file was not opened" << std::endl;
		return;
	}
}
void User::CreateUser(std::vector<User>& Users) 
{
	
	static short int flag0 = 0;
	unsigned long long int Tc = 0;
	std::string Password = "";
	
	while (flag0<3) 
	{
		bool ForController = true;
		std::cout << "Please enter your identity number : ";
		std::cin >> Tc;
		std::cin.ignore();
		for (int i = 0; Users.size() > i; i++) {
			if (Users[i].getTC() == Tc) {
				std::cout << "The acount is available Please Login!" << std::endl;
				//One identity number can be used just one of us!
				flag0++;
				ForController = false;
				break;
			}
		}
		if (ForController == true) 
		{
			std::cout << "Please enter your password : ";
			std::getline(std::cin, Password);

			bool BigLetterController = false;
			bool SmallLetterController = false;
			int LengthOfPassword = Password.size();

			for (int i = 0; Password.size() > i; i++) {
				char c = Password[i];
				if (c >= 65 && c <= 90) {
					BigLetterController = true;
					continue;
				}
				if (c >= 97 && c <= 122) {
					SmallLetterController = true;
					continue;
				}
			}
			//deneme amacýyla yaptým
			/*std::cout << Tc << std::endl;
			std::cout << Password << std::endl;
			std::cout << BigLetterController << std::endl;
			std::cout << SmallLetterController << std::endl;
			*/
			if (LengthOfPassword < 8) {
				std::cout << "Your password must have at least minimum eight characters!" << std::endl;
				return CreateUser(Users);
			}
			if (BigLetterController != true || SmallLetterController != true) {
				std::cout << "Your password must have at least one big and small character!" << std::endl;
				return CreateUser(Users);
			}

			long double OwnUserMoney = 0;
			std::cout << "Please enter how many money do you have : ";
			std::cin >> OwnUserMoney;
			std::cin.ignore();
			if (OwnUserMoney <= 0) {
				std::cout << "Dude You need to make money to invest in!" << std::endl;
				flag0++;
				return CreateUser(Users);
			}

			//Here we are gonna save our users datas
			Wallet tempUserWallet;

			tempUserWallet.Deposit(OwnUserMoney);

			tempUserWallet.MyCoins.push_back({ "BTC", 0.0 });
			tempUserWallet.MyCoins.push_back({ "ETH", 0.0 });
			tempUserWallet.MyCoins.push_back({ "SOL", 0.0 });
			tempUserWallet.MyCoins.push_back({ "TRX", 0.0 });
			tempUserWallet.MyCoins.push_back({ "AVAX", 0.0 });



			User tempUser(Tc, User::Encrypter(Password),tempUserWallet);
			Users.push_back(tempUser);

			User::UserLogSave(Tc, User::Encrypter(Password),tempUserWallet);

			User::UserDataSave(Tc, User::Encrypter(Password),tempUserWallet);

			std::cout << "You have created an acount succesfully!" << std::endl;

			return;

		}
		


	}

}
User* User::LoginSystem(std::vector<User>& Users) {
	unsigned long long int temp_tc=0;
	std::string temp_password = "";
	static int counter = 0;

	while (counter < 3) {

		std::cout << "Please enter your ID : ";
		std::cin >> temp_tc;
		std::cin.ignore();

		std::cout << "Please enter your Password : ";
		std::getline(std::cin, temp_password);

		
		short int index = -1;
		for (int i = 0; Users.size() > i; i++) {
			if (Users[i].getTC() == temp_tc && Users[i].getHash()==User::Encrypter(temp_password)) {
				index = i;
				break;
			}
			
		}
		if (index !=-1) {
			std::cout << "You entered succesfully! " << std::endl;
			return &Users[index];
		}
		std::cout << "Wrong ID or Password Please try again ! " << std::endl;
		std::cout << "Attempts Left : " << 3 - counter -1<< std::endl;
		counter++;

	}
	std::cout << "You have tried so many times please take a breahte before you try! " << std::endl;
	return nullptr;
}
//I dont think to use this function but I wrote in case I could want!
void User::UserLogReader(std::vector<User>& Users) {
	
	std::ifstream LogReader("log_data\\Log.txt");

	if (bool(LogReader) == true) {
		std::string line = "";

		while (std::getline(LogReader, line)) {
			std::cout << line << std::endl;
		}
		
		LogReader.close();
	}
	else {
		std::cout << "Log Reader file was NOT opened!!!" << std::endl;
	}
}
void User::UserLoad(std::vector<User>& Users) {

	std::ifstream UserLoader("log_data\\UserData.txt");

	if (bool(UserLoader) == true) {
		unsigned long long int temp_Tc = 0;
		unsigned long long int Hash = 0;
		long double amofUSDT = 0;
		long double tBTC = 0;
		long double tETH = 0;
		long double tSOL = 0;
		long double tAVAX = 0;
		long double tTRX = 0;

		char buffer = ',';
		while (UserLoader >> temp_Tc >> buffer >> Hash>>buffer
			>>amofUSDT>>buffer>>tBTC >>buffer>>tETH >> buffer >> tSOL>>buffer
			>>tTRX>>buffer >>tAVAX) {

			Wallet TempWalletForLoad;
			
			TempWalletForLoad.MyCoins[0].amount = tBTC;
			TempWalletForLoad.MyCoins[1].amount = tETH;
			TempWalletForLoad.MyCoins[2].amount = tSOL;
			TempWalletForLoad.MyCoins[3].amount = tTRX;
			TempWalletForLoad.MyCoins[4].amount = tAVAX;
			TempWalletForLoad.setAMofUSDT(amofUSDT);

			User tempLoadedUser(temp_Tc, Hash,TempWalletForLoad);
			Users.push_back(tempLoadedUser);
		}
		UserLoader.close();
		std::cout << "All Users Loaded successfully!" << std::endl;
	}
	else {
		std::cout << "User Loader file was NOT opened! " << std::endl;
	}
}