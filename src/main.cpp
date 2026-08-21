#include"forex_bot.h"
#include"currency_handler.h"



int main(int argc, char* argv[]){

    #ifdef GETCURRENCY

    currency_handler::get_currency_info();

    #endif



    #ifdef BOT

    forex_bot bot = forex_bot();
    
    bot.start_bot();

    #endif

    return 0;
}

