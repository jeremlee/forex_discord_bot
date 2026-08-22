#include<iostream>
#include<fstream>
#include<cstdlib>
#include<nlohmann/json.hpp>
#include<unordered_map>
#include<sstream>
#include<iomanip>
#include<stdexcept>
#include<cctype>

#include"forex_bot.h"
#include"macro_defs.h"
#include"currency_handler.h"

nlohmann::json json_data;

forex_bot::forex_bot() try : bot_(std::getenv("BOT_TOKEN")),
                        command_handler_{
                            {"help",    &forex_bot::handle_help},
                            {"listall", &forex_bot::handle_listall},
                            {"convert", &forex_bot::handle_convert}
                        } 
{
    
    std::ifstream json_file(CURRENCY_INFO_LOCATION);
    if(!json_file.is_open()){
        std::cout << "Currently in use\n";
        std::exit(1);
    }

    json_file >> json_data;

   

    bot_.on_slashcommand([this](const dpp::slashcommand_t& event){

        std::string cmd_name = event.command.get_command_name();
        auto it = command_handler_.find(cmd_name);
        
        if(it != command_handler_.end()){

            try{
                (this->*(it->second))(event);
            } catch(const std::logic_error& e){
                std::string error_msg(e.what());
                event.reply(error_msg);
            } 
            
        } else{
            std::string error_msg("Command not found!");
            event.reply(error_msg);
        }

    });
    
} catch(const std::logic_error& e){
    std::cout << "Token not found in environment variables!\n";
    std::exit(1);
}

forex_bot::~forex_bot(){}

void forex_bot::start_bot(){

    bot_.on_log(dpp::utility::cout_logger());

    bot_.on_ready([this](const dpp::ready_t& event){
        std::cout << "Running\n";
        
        //
        dpp::slashcommand help_cmd("help", "List all available bot commands", bot_.me.id);
        bot_.global_command_create(help_cmd);

        dpp::slashcommand listall_cmd("listall", "List all available currencies", bot_.me.id);
        bot_.global_command_create(listall_cmd);

        dpp::slashcommand convert_cmd("convert", "Convert a currency to another", bot_.me.id);

            convert_cmd.add_option(dpp::command_option(dpp::co_number, "amount", "The amount to convert", true));
            convert_cmd.add_option(dpp::command_option(dpp::co_string, "from", "The base currency code (e.g. USD / usd)", true));
            convert_cmd.add_option(dpp::command_option(dpp::co_string, "to", "The target currency code (e.g. EUR / eur)", true));
            

        bot_.global_command_create(convert_cmd);
        //
        
    });
    std::cout << "Attempting to start bot with token length: " << bot_.token.length() << "\n";
    bot_.start(dpp::st_wait);
}

void forex_bot::handle_help(const dpp::slashcommand_t& event){
    std::string help_str = "```Commands:\n /help\n /listall\n /convert <amount> <currency> <other currency>```";
    event.reply(help_str);
    return;
}

void forex_bot::handle_listall(const dpp::slashcommand_t& event){

    std::string result_str = "```";

    auto it = json_data.begin();
    auto end = json_data.end();

    while (it != end){
        if (it->contains("quote")) {
            result_str += (*it)["quote"].get<std::string>() + " ";
        }

        it++;
    }

    result_str += "```";

    event.reply(result_str);
    return;
}

void forex_bot::handle_convert(const dpp::slashcommand_t& event){

    std::string from_currency = std::get<std::string>(event.get_parameter("from"));
    std::string to_currency = std::get<std::string>(event.get_parameter("to"));

    for(char& c : from_currency){ c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); }
    for(char& c : to_currency){ c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); }

    double amount = std::get<double>(event.get_parameter("amount")); 

    std::string date = "Unknown";
    double result;

    currency_handler::convert_currency(json_data, from_currency, amount, to_currency, result, date);

    std::ostringstream amount_stream_obj;
    amount_stream_obj << std::fixed << std::setprecision(2) << amount;

    std::ostringstream result_stream_obj;
    result_stream_obj << std::fixed << std::setprecision(2) << result;

    std::string reply_msg = "```Date: " + date + "\n\n" + amount_stream_obj.str() + " " + from_currency + "\t=\t" + result_stream_obj.str() + " " + to_currency + "```";

    event.reply(reply_msg);

    return;
}

