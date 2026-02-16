#include "GenericHashMap.h"

std::vector<std::string> ConfigManager::parse_line(const std::string &line) const {
    std::vector<std::string> results{};
    std::string line_edited(line);

    for (const auto& itr : comments_enc) {
        size_t comment_begin_idx = line_edited.find(itr.first);
        size_t cur_r_enc_len = itr.second.length();
        if (comment_begin_idx != std::string::npos) {
            line_edited.erase(comment_begin_idx, line_edited.find(itr.second) + cur_r_enc_len - comment_begin_idx);
        }
    }
    line_edited = strip_l_and_f_spaces(line_edited);
    if (line_edited.empty()) {
        return results;
    }

    // Get type and push back to results.at(0)
    const size_t type_end_idx = line_edited.find(type_name_dl);
    results.push_back(line_edited.substr(0, type_end_idx));
    line_edited = line_edited.substr(type_end_idx + type_name_dl_len);

    // Get name and push back to results.at(1)
    const size_t name_end_idx = line_edited.find(name_val_dl);
    results.push_back(line_edited.substr(0, name_end_idx));
    line_edited = line_edited.substr(name_end_idx + name_val_dl_len);

    // Get value and push back to results.at(2)
    const size_t value_end_idx = line_edited.find(entry_stop_str);
    results.push_back(line_edited.substr(0, value_end_idx));
    //line_edited = line_edited.substr(value_end_idx + entry_stop_str_len);

    return results;
}

std::string ConfigManager::pack_type_for_save(const std::string &type, const std::string &name, const std::string &value) const {
    return type + type_name_dl + name + name_val_dl + value + entry_stop_str;
}

err ConfigManager::save_config_to_file(std::ios_base::openmode dst_file_open_mode) const {
    if (needs_saving == false) {
        return ERR_OK;
    }
    err errflag = err::ERR_OPEN;
    std::ofstream dst_file(filepath, dst_file_open_mode);
    if (dst_file.is_open()) {
        if (!head_msg.empty()) {
            dst_file << head_msg_enc[0] + head_msg + head_msg_enc[1] + "\n";
        }
        for (const auto& key_val_pair : hashmap) {
            std::string cur_name = key_val_pair.first;
            std::string cur_type, cur_value;
            key_val_pair.second->get_typename(&cur_type);
            key_val_pair.second->write_val_string(&cur_value);

            dst_file << pack_type_for_save(cur_type, cur_name, cur_value) + "\n";
        }
        dst_file.close();
        errflag = err::ERR_OK;
    }
    return errflag;
}

err ConfigManager::read_config_from_file(std::ios_base::openmode src_file_open_mode) {
    std::ifstream src_file(filepath, src_file_open_mode);
    if (!src_file.is_open()) {
        return err::ERR_OPEN;
    }
    std::string buff;
    while (getline(src_file, buff)) {
        const std::vector results = parse_line(buff);
        if (results.empty()) {
            continue;
        }
        switch (add_var(results.at(0), results.at(1), results.at(2), false)) {
            case err::ERR_OK: break;
            case err::ERR_NO_SUCH_TYPE: return err::ERR_NO_SUCH_TYPE;
            default: return err::ERR_NONSPECIFIC;
        }
    }
    return err::ERR_OK;
}

err ConfigManager::add_var(const std::string &type, const std::string &name, const std::string &value, const bool& set_needs_saving) {
    if (set_needs_saving) {
        needs_saving = true;
    }

    GenericEntry* new_entry = nullptr;

    if (type == "int") {
        new_entry = new IntEntry;
    } else if (type == "string") {
        new_entry = new StringEntry;
    } else if (type == "vector_string") {
        new_entry = new VectorStringEntry;
    } else {
        return err::ERR_NO_SUCH_TYPE;
    }

    new_entry->read_val_string(value);

    if (const auto itr = hashmap.find(name); itr != hashmap.end()) {
        delete itr->second;
        itr->second = new_entry;
    } else {
        hashmap.emplace(name, new_entry);
    }


    return err::ERR_OK;
}

err ConfigManager::read_var(const std::string &name, int &value_out) const {
    const auto& itr = hashmap.find(name);
    if (itr ==hashmap.end()) {
        return ERR_VAR_NOT_FOUND;
    }
    std::string type;
    itr->second->get_typename(&type);
    if (type != "int") {
        return ERR_WRONG_TYPE;
    }
    const auto* entry = dynamic_cast<IntEntry*>(itr->second);
    value_out = entry->get();
    return ERR_OK;
}

err ConfigManager::read_var(const std::string &name, std::string &value_out) {
    const auto& itr = hashmap.find(name);
    if (itr ==hashmap.end()) {
        return ERR_VAR_NOT_FOUND;
    }
    std::string type;
    itr->second->get_typename(&type);
    if (type != "string") {
        return ERR_WRONG_TYPE;
    }
    const auto* entry = dynamic_cast<StringEntry*>(itr->second);
    value_out = entry->get();
    return ERR_OK;
}

err ConfigManager::read_var(const std::string &name, std::vector<std::string> value_out) {
    const auto& itr = hashmap.find(name);
    if (itr ==hashmap.end()) {
        return ERR_VAR_NOT_FOUND;
    }
    std::string type;
    itr->second->get_typename(&type);
    if (type != "vector_string") {
        return ERR_WRONG_TYPE;
    }
    const auto* entry = dynamic_cast<VectorStringEntry*>(itr->second);
    value_out = entry->get();
    return ERR_OK;
}

void ConfigManager::init(
    const std::string& type_name_dl_,
    const std::string& name_val_dl_,
    const std::string& entry_stop_str_,
    const std::string& filepath_,
    const std::string& head_msg_,
    const std::vector<std::string>& head_msg_enc_,
    const std::unordered_map<std::string, std::string>& comments_enc_
) {
    type_name_dl = type_name_dl_;
    type_name_dl_len = type_name_dl.length();
    name_val_dl = name_val_dl_;
    name_val_dl_len = name_val_dl.length();
    entry_stop_str = entry_stop_str_;
    entry_stop_str_len = entry_stop_str.length();
    filepath = filepath_;
    head_msg = head_msg_;
    head_msg_enc = head_msg_enc_;
    comments_enc = comments_enc_;
}

void ConfigManager::clear_config() {
    for (const auto& key_val_pair : hashmap) {
        delete key_val_pair.second;
    }
    hashmap.clear();
}
