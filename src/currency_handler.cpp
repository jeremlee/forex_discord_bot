#include<cstddef>
#include<cstdio>
#include<curl/curl.h>
#include<stdexcept>

#include"currency_handler.h"
#include"macro_defs.h"



void currency_handler::get_currency_info(){
    CURL* curl = curl_easy_init();
    if(curl != NULL){

        std::FILE* json_file = std::fopen(CURRENCY_INFO_LOCATION, "w");

        if(json_file == NULL){
            std::printf("Error opening file\n");
            return;
        }

        CURLcode result;

        curl_easy_setopt(curl, CURLOPT_URL, FRANKFURTER_API_LINK);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, std::fwrite);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, json_file);

        result = curl_easy_perform(curl);

        if(result != CURLE_OK){
            std::printf("CURLE_OK not OK!\n");
        }

        curl_easy_cleanup(curl);

        std::fclose(json_file);
    }
    return;
}



void currency_handler::convert_currency(nlohmann::json& data, std::string& currency1, double& amount, std::string& currency2, double& result, std::string& date){

    if(amount <= 0){
        throw std::invalid_argument("Amount cannot be zero or less!");
    }

    double currency1_value = -1.0;
    double currency2_value = -1.0;

    auto it = data.begin();
    auto end = data.end();

    if(it->contains("date")){
        date = (*it)["date"].get<std::string>();
    }

    while (it != end) {
        if(it->contains("quote") && (*it)["quote"] == currency1){
           currency1_value = (*it)["rate"].get<double>();
        }
        if(it->contains("quote") && (*it)["quote"] == currency2){
           currency2_value = (*it)["rate"].get<double>();
        }
        it++;
    }

    if(currency1_value == -1.0 || currency2_value == -1.0){
        throw std::invalid_argument("Currency does not exist!");
    }
   

    if(currency1_value == 0){
        std::printf("Currency 1 is 0 for some reason\n");
        throw std::logic_error("Currency 1 is 0 for some reason, should not happen.");
    }

    result = amount * (currency2_value / currency1_value);
    
    return;
}

