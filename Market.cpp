#include "Market.h"

long double getPrice(std::string Item) {
	std::string url = "https://api.binance.com/api/v3/ticker/price?symbol=" + Item +"USDT";

	
	cpr::Response r = cpr::Get(cpr::Url{ url });


	if (r.status_code == 200) {
		json gelenkutu = json::parse(r.text);
		std::string pricewithString = gelenkutu["price"];
		long double PriceOfItem = std::stod(pricewithString);
		return PriceOfItem;
	}
	else {
		std::cout << "The price of crypto does not get from the bank Please try again !" << std::endl;
		std::cout << "Error Code : " << r.status_code << std::endl;
	}
}
void BuyCoin(std::string TCoin, User* ptr,long double miktar) {
	system("cls");
	if (TCoin != "BTC" && TCoin != "ETH" && TCoin != "SOL" && TCoin !="TRX" && TCoin != "AVAX") {
		std::cout << "Please enter available coin name !" << std::endl;
		return;
	}
	if (ptr->UserWallet.getAmountOfUSDT() < getPrice(TCoin) * miktar) {
		std::cout << "You do not have enough money to buy it!" << std::endl;
		std::cout << "Current Your Wallet : " << ptr->UserWallet.getAmountOfUSDT() << std::endl;
		return;
	}
	long double a = getPrice(TCoin) * (miktar);
	a = ptr->UserWallet.getAmountOfUSDT() - a;
	ptr->UserWallet.setAMofUSDT(a);
	ptr->UserWallet.MyCoins[getINDEX(TCoin)].amount = miktar;

	std::cout << " " << TCoin << "bought : " << miktar << "that much." << std::endl;
	std::cout << "Your Current balance is : " << ptr->UserWallet.getAmountOfUSDT() << std::endl;
	std::cout << "Buying operation is succesfull! " << std::endl;
	system("pause");
	
}
void SellCoin(std::string TCoin, User* ptr, long double miktar) {
	system("cls");
	if (TCoin != "BTC" && TCoin != "ETH" && TCoin != "SOL" && TCoin != "TRX" && TCoin != "AVAX") {
		std::cout << "Please enter available coin name !" << std::endl;
		return;
	}
	if (ptr->UserWallet.MyCoins[getINDEX(TCoin)].amount < miktar) {
		std::cout << "Bro you do not have " << TCoin << " as much as you wanna sell!" << std::endl;
		std::cout << "You have " << TCoin << " : " << ptr->UserWallet.MyCoins[getINDEX(TCoin)].amount << std::endl;
		return;
	}
	long double a =getPrice(TCoin)*miktar;
	ptr->UserWallet.setAMofUSDT(a);
	ptr->UserWallet.MyCoins[getINDEX(TCoin)].amount -= miktar;
	std::cout << "The sell operation is succesfull!" << std::endl;
	system("pause");
	
}
short int getINDEX(std::string TCoin) {
	if (TCoin == "BTC") return 0;
	else if (TCoin == "ETH") return 1;
	else if (TCoin == "SOL") return 2;
	else if (TCoin == "TRX") return 3;
	else if (TCoin == "AVAX") return 4;
	else return -1;
}
