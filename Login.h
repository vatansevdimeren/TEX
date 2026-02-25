#ifndef LOGIN_H
#define LOGIN_H
void ReadWhoWeAre();
#include <iostream>
#include <vector>
#include "Wallet.h"

short int MainMenüForUser();

class User {
	private:
		unsigned long long int TC;
		unsigned long long int PasswordHash;
	public:
		Wallet UserWallet;
		std::vector<User> Users;
		User(unsigned long long int T, unsigned long long int PassworedH,Wallet Uw) :
			TC(T),
			PasswordHash(PassworedH),
			UserWallet(Uw)
		{}

		//Get Functions
		unsigned long long int getTC();
		unsigned long long int getHash();

		
		static unsigned long long int  Encrypter(std::string TempPassword);

		static void UserLogSave(unsigned long long int savedTc,unsigned long long int savedHash,Wallet UserW);

		static void UserDataSave(unsigned long long int savedTc, unsigned long long int savedHash,Wallet UserW);
		//I might change the UserDataSave function because it just saves User's Tc and hash the function needs to save more than it did.

		static void UserLogReader(std::vector<User>& Users);

		static void CreateUser(std::vector<User>& Users);


		static User* LoginSystem(std::vector<User>& Users);

		static void UserLoad(std::vector<User>& Users);
};



#endif // !LOGIN_H

