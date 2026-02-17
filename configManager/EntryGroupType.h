#ifndef CONFIGMANAGER_ENTRYGROUPTYPE_H
#define CONFIGMANAGER_ENTRYGROUPTYPE_H

#include <string>
#include <vector>

#include "Helpers.h"
#include "Types.h"
#include "GenericHashMap.h"

class GenericEntryGroup : public GenericEntry, public ConfigManager {
public:
    ~GenericEntryGroup() override = default;
    GenericEntryGroup() {
        this->type_name = "generic_entry_group";
    }

    void write_val_string(std::string* dst_string) override = 0;

    virtual void read_val_string(const std::vector<std::string> &src_strings) = 0;

    void read_val_string(const std::string &src_string) final;
};


class MixedEntryGroup : public GenericEntryGroup {
public:
    ~MixedEntryGroup() override = default;

    MixedEntryGroup() {
        this->type_name = "mixed_entry_group";
    }

    void write_val_string(std::string *dst_string) override;

    void read_val_string(const std::vector<std::string> &src_strings) override;

    err add_var(const std::string &type, const std::string &name, const std::string &value);
};




#endif //CONFIGMANAGER_ENTRYGROUPTYPE_H