#ifndef CONFIGMANAGER_GENERICHASHMAP_H
#define CONFIGMANAGER_GENERICHASHMAP_H
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <fstream>
#include <map>

#include "Types.h"
#include "Helpers.h"

typedef int err_t;
typedef std::unordered_map<std::string, GenericEntry*> GenHashMap;


enum err {
    ERR_OK,
    ERR_OPEN,
    ERR_SAVE,
    ERR_READ,
    ERR_NO_SUCH_TYPE,
    ERR_WRONG_TYPE,
    ERR_VAR_NOT_FOUND,
    ERR_NONSPECIFIC
};

class ConfigManager {
private:
    GenHashMap hashmap; // Config storage

    std::string type_name_dl;
    std::size_t type_name_dl_len{};
    std::string name_val_dl;
    std::size_t name_val_dl_len{};
    std::string entry_stop_str;
    std::size_t entry_stop_str_len{};
    std::string filepath;
    std::string head_msg;
    std::vector<std::string> head_msg_enc;
    std::unordered_map<std::string, std::string> comments_enc;
    bool needs_saving{false};

    std::vector<std::string> parse_line(const std::string& line) const;
    std::string pack_type_for_save(const std::string& type, const std::string& name, const std::string& value) const;

public:
    ConfigManager() = default;
    err save_config_to_file(std::ios_base::openmode dst_file_open_mode = std::ios_base::out) const;
    err read_config_from_file(std::ios_base::openmode src_file_open_mode = std::ios_base::in);
    err add_var(const std::string& type, const std::string& name, const std::string& value, const bool& set_needs_saving = true);
    err read_var(const std::string& name, int& value_out) const; // For int
    err read_var(const std::string& name, std::string& value_out); // For string
    err read_var(const std::string& name, std::vector<std::string> value_out); // For Vector<string>
    void init(
        const std::string& type_name_dl_,
        const std::string& name_val_dl_,
        const std::string& entry_stop_str_,
        const std::string& filepath_,
        const std::string& head_msg_,
        const std::vector<std::string>& head_msg_enc_,
        const std::unordered_map<std::string, std::string>& comments_enc_
    );
    void clear_config();
};

#endif //CONFIGMANAGER_GENERICHASHMAP_H
