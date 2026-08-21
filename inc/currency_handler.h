#ifndef _CURRENCY_HANDLER_H_
#define _CURRENCY_HANDLER_H_

#include<nlohmann/json.hpp>


class currency_handler{


public:
    static void get_currency_info();

    static void convert_currency(nlohmann::json& data, std::string& currency1, double& amount, std::string& currency2, double& result, std::string& date);

};


#endif