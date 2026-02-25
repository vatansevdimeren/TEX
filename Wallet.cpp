#include "Wallet.h"
#include "Market.h"
#include <iostream>
#include <vector>
#include <string>
void Wallet::Deposit(long double DepositAmount) {
	this->AmountOfUSDT += DepositAmount;
}
long double Wallet::getAmountOfUSDT() {
	return this->AmountOfUSDT;
}
void Wallet::LookMyWallet() {
    std::cout << "\n--- MY WALLET ---" << std::endl;
    std::cout << "USDT : " << this->getAmountOfUSDT() << " $" << std::endl;

    for (int i = 0; i < MyCoins.size(); i++) {
        if (this->MyCoins[i].amount > 0) { // Sadece 0'dan büyükleri göster
            std::cout << this->MyCoins[i].symbol << "  : " << this->MyCoins[i].amount << std::endl;
        }
    }
    std::cout << "Total USDT : " << getPrice("BTC") * this->MyCoins[0].amount +
        getPrice("ETH") * this->MyCoins[1].amount + getPrice("SOL") * this->MyCoins[2].amount + 
        getPrice("TRX")* this->MyCoins[3].amount+
        getPrice("AVAX")*  this->MyCoins[4].amount +this->getAmountOfUSDT() << " $"<<std::endl;
    std::cout << "-----------------" << std::endl;
}
bool Wallet::isAvailableForCoin(std::string CoinName) {
    if (CoinName == "TRX" || CoinName == "AVAX" || CoinName == "BTC" || CoinName == "ETH" || CoinName == "SOL") {
        return true;
    }
    return false;
}
