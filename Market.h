#ifndef MARKET_H
#define MARKET_H
#include <iostream>
#include <string>
#include <cpr/cpr.h> 
#include <nlohmann/json.hpp>
#include <thread>              
#include <chrono>
#include "Login.h"

using json = nlohmann::json;

long double getPrice(std::string Item);
short int getINDEX(std::string TCoin);
void BuyCoin(std::string TCoin,User* ptr,long double miktar);
void SellCoin(std::string TCoin, User* ptr, long double miktar);

#endif
