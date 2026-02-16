#ifndef CONFIGMANAGER_TYPES_H
#define CONFIGMANAGER_TYPES_H
#include <sstream>
#include <string>
#include "Helpers.h"


// https://jianzhongdev.github.io/VisionTechInsights/posts/building_a_configuration_file_parser_with_cpp/
class GenericEntry {
protected:
    std::string type_name;
public:
    virtual ~GenericEntry() = default;
    GenericEntry() {
        this->type_name = "generic_entry";
    }
    void get_typename(std::string *dst_string) const {
        *dst_string = this->type_name;
    }
    virtual void write_val_string(std::string* dst_string) = 0;
    virtual void read_val_string(const std::string& src_string) = 0;
};

template<typename data_t>
class TypedEntry : public GenericEntry {
protected:
    data_t data;
public:
    ~TypedEntry() override = default;
    TypedEntry() {
        this->type_name = "typed_entry";
    }
    TypedEntry(data_t data_in) : TypedEntry() {
        this->data = static_cast<data_t>(data_in);
    }
};

template<typename data_t>
class VectorPrimitiveTypeEntry : public TypedEntry<std::vector<data_t>> {
protected:
	std::string vec_str_dl = ",";
	std::string vec_str_enclosure[2] = { "{", "}" };
public:
	VectorPrimitiveTypeEntry() {
		this->type_name = "vector_primitivetype";
	}

	VectorPrimitiveTypeEntry(const std::vector<data_t>& data_in) : VectorPrimitiveTypeEntry() {
		this->data = static_cast<std::vector<data_t>>(data_in);
	}

    virtual std::vector<data_t> get() const {
	    return this->data;
	}
    virtual void set(const std::vector<data_t>& data_in) {
	    this->data = data_in;
	}

	void write_val_string(std::string* dst_string) override {
		std::stringstream result_strstream;
		const unsigned data_len = this->data.size();
		unsigned count = 0;

		// iterate through data vector
		result_strstream << this->vec_str_enclosure[0];
		for (auto itr = this->data.begin(); itr != this->data.end(); ++itr) {
			result_strstream << *itr;
			count++;
			if (count < data_len) result_strstream << this->vec_str_dl;
		}
		result_strstream << this->vec_str_enclosure[1];

		*dst_string = result_strstream.str();
	}

	virtual void read_val_string(const std::string& src_string) override {
		std::string tmp_str = get_string_between_enclosures(src_string, vec_str_enclosure[0], vec_str_enclosure[1]);
		std::vector<std::string> val_strs = get_values_from_delimitered_string(tmp_str, this->vec_str_dl);

		if (std::is_fundamental_v<data_t>) {
			this->data.clear();
			for (const auto& itr : val_strs) {
				data_t tmp_val;
				std::stringstream(itr) >> tmp_val;
				this->data.push_back(tmp_val);
			}
		}
	}
};

class VectorStringEntry : public VectorPrimitiveTypeEntry<std::string> {
protected:
	std::string str_enclosure[2] = {"\"", "\""};
public:
	VectorStringEntry(const std::vector<std::string>& data_in = { ""}) {
		this->type_name = "vector_string";
		this->data = static_cast<std::vector<std::string>>(data_in);
	}

	void write_val_string(std::string *dst_string) override {
		std::stringstream result_strstream;
		const unsigned data_len = this->data.size();
		unsigned count = 0;

		// iterate through data vector
		result_strstream << this->vec_str_enclosure[0];
		for (const auto& itr : this->data) {
			result_strstream << str_enclosure[0] << itr << str_enclosure[1];
			count++;
			if (count < data_len) {
				result_strstream << this->vec_str_dl;
			}
		}
		result_strstream << this->vec_str_enclosure[1];

		*dst_string = result_strstream.str();
	}

    void read_val_string(const std::string& src_string) override {
		std::string tmp_str = get_string_between_enclosures(src_string, vec_str_enclosure[0], vec_str_enclosure[1]);
		std::vector<std::string> val_strs = get_values_from_delimitered_string(tmp_str, this->vec_str_dl);

		this->data.clear();
		for (const auto& itr : val_strs) {
			std::string tmp_val;
			std::stringstream(itr) >> tmp_val;
			tmp_val = get_string_between_enclosures(tmp_val, str_enclosure[0], str_enclosure[1]);
			this->data.push_back(tmp_val);
		}
	}

};

template<typename data_t>
class PrimitiveTypeEntry : public TypedEntry<data_t> {
public:
    ~PrimitiveTypeEntry() override = default;
    PrimitiveTypeEntry() {
        this->type_name = "primitive_entry";
    }
    PrimitiveTypeEntry(const data_t& data_in) : PrimitiveTypeEntry() {
        this-> data = static_cast<data_t>(data_in);
    }
    virtual void write_val_string(std::string* dst_string) override {
        *dst_string = std::to_string(this->data);
    }
    virtual void read_val_string(const std::string& src_string) override {
        if (std::is_fundamental_v<data_t>) {
            std::stringstream(src_string) >> this->data;
        }
    }
    virtual data_t get() const {
        return this->data;
    }
    virtual void set(const data_t& data_in) {
        this->data = data_in;
    }
};

// Specific types

class IntEntry : public PrimitiveTypeEntry<int> {
// protected:
    

public:
    ~IntEntry() override = default;

    IntEntry(const int data_in = 0) {
        this->type_name = "int";
        this->data = data_in;
    }


};

class StringEntry : public TypedEntry<std::string> {
protected:
    std::string str_enclosure[2] = {"\"", "\""}; // String always sits between quotes in config file
public:
    ~StringEntry() override = default;

    StringEntry(const std::string& data_in = "") {
        this->type_name = "string";
        this->data = data_in;
    }
    void write_val_string(std::string *dst_string) override {
        // Add quotes around string before writing
        *dst_string = str_enclosure[0] + this->data + str_enclosure[1];
    }

    void read_val_string(const std::string &src_string) override {
        // Remove quotes around string after reading
        this->data = get_string_between_enclosures(src_string, str_enclosure[0], str_enclosure[1]);
    }

    std::string get() const{
        return data;
    }

    void set(const std::string& data_in) {
        data = data_in;
    }

};

#endif //CONFIGMANAGER_TYPES_H