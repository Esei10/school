#include <iostream>

#include "Types.h"
#include "GenericHashMap.h"

const std::string TYPE_NAME_DL = " ";
const std::string NAME_VAL_DL = " = ";
const std::string ENTRY_STOP_STR = ";";
const std::string BASEDIR = "/home/apeku/Desktop/work/c++/configManager/";
const std::string FILEPATH = BASEDIR + "test.conf";
const std::string HEAD_MSG = "Hello world";
const std::vector<std::string> HEAD_MSG_ENC = {"/*", "*/"};
const std::unordered_map<std::string, std::string> COMMENTS_ENC = { {"//", "\n"}, {"/*", "*/"} };
constexpr bool READ_FROM_CONFIG_ON_START = true;

ConfigManager conf;

void initConfigManager() {
    conf.init(TYPE_NAME_DL, NAME_VAL_DL, ENTRY_STOP_STR, FILEPATH, HEAD_MSG, HEAD_MSG_ENC, COMMENTS_ENC);
}
void readConfig() {
    conf.read_config_from_file();
}
void init(const bool& read_config) {
    initConfigManager();
    if (read_config) {
        readConfig();
    }
}
void exit() {
    err res = conf.save_config_to_file(); // Only saves if changes are made after first load
    conf.clear_config();
}

int main () {
    init(READ_FROM_CONFIG_ON_START);
    err returned = conf.read_config_from_file();
    std::atexit(exit);
}
