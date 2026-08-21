#ifndef _FOREX_BOT_H_
#define _FOREX_BOT_H_


#include<dpp/dpp.h>

class forex_bot{

    dpp::cluster bot_;

    using COMMAND_HANDLER = void(forex_bot::*)(const dpp::slashcommand_t&);
    const std::unordered_map<std::string, COMMAND_HANDLER> command_handler_;

    void handle_help(const dpp::slashcommand_t& event);

    void handle_listall(const dpp::slashcommand_t& event);

    void handle_convert(const dpp::slashcommand_t& event);

public:

    forex_bot();

    ~forex_bot();

    void start_bot();


};


#endif