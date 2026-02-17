#include "EntryGroupType.h"



void GenericEntryGroup::read_val_string(const std::string &src_string) {
    std::string use_val_so_no_warn = src_string;
    use_val_so_no_warn=use_val_so_no_warn.substr(0, 0);
    return; // DO NOT REMOVE, CAUSES CRASHES
}

void MixedEntryGroup::write_val_string(std::string *dst_string) {
    std::stringstream result_strstream;

    *dst_string = result_strstream.str();
    //TODO: Implement this. Also add a special case in ConfigManager::save_config_to_file and pack_type_for_save so they dont add a = and add a };; after the end.
}

void MixedEntryGroup::read_val_string(const std::vector<std::string> &src_strings) {
    bool reading_group = false;
    std::string group_type, group_name;
    std::vector<std::string> group_data{};

    for (const auto& line : src_strings) {
        if (reading_group == false) {
            std::vector<std::string> results;
            results= parse_line(line);
            if (results.empty()) {
                continue;
            }

            // If group was read, go into reading group mode
            if (results.at(0) == "mixed_entry_group") {
                reading_group = true;
                group_type = results.at(0);
                group_name = results.at(1);
                // Skip rest of code, because we have nothing more to do this line as it only declares group_{type,name}
                continue;
            }
            add_var(results.at(0), results.at(1), results.at(2));
        } else if (reading_group == true) {
            if (line.find(group_enc.at(1)) != std::string::npos) {
                reading_group = false;
                add_group(group_type, group_name, group_data, false);
                group_data.clear();
                continue;
            }
            group_data.push_back(line);
            continue;
        }

    }
}


err MixedEntryGroup::add_var(const std::string &type, const std::string &name, const std::string &value) {
    GenericEntry* new_entry = nullptr;

    if (type == "int") {
        new_entry = new IntEntry;
    } else if (type == "string") {
        new_entry = new StringEntry;
    } else if (type == "string_vector") {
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
