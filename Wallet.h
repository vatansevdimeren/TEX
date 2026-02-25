#ifndef WALLET_H
#define WALLET_H
#include <string>
#include <vector>
struct Coin {
	std::string symbol;
	long double amount=0;

};
class Wallet{
	private:
		long double AmountOfUSDT=0;
		
	public:
		
		std::vector<Coin> MyCoins;

		Wallet(long double USDT):AmountOfUSDT(USDT){}

		Wallet() { 
		this->AmountOfUSDT = 0;

		MyCoins.push_back({ "BTC", 0.0 });
		MyCoins.push_back({ "ETH", 0.0 });
		MyCoins.push_back({ "SOL", 0.0 });
		MyCoins.push_back({ "TRX", 0.0 });
		MyCoins.push_back({ "AVAX", 0.0 });

		}

		void Deposit(long double DepositAmount);

		//Get function!
		long double getAmountOfUSDT();

		void LookMyWallet();


		bool isAvailableForCoin(std::string CoinName);
		
		void setAMofUSDT(long double x) {
			AmountOfUSDT = x;
		}
};

#endif // !WALLET_H
