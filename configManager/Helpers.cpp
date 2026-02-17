//
// Created by apeku on 14.02.26 г..
//

#include "Helpers.h"

#include <oneapi/tbb/profiling.h>

std::string get_string_between_enclosures(const std::string &str_in, const std::string &start_enclosure, const std::string &end_enclosure) {
    if (start_enclosure.empty() or end_enclosure.empty()) {
        return str_in;
    }

    std::size_t start_idx = 0, end_idx = 0;
    const std::size_t begin_enc_len = start_enclosure.length();

    start_idx = str_in.find(start_enclosure);
    if ( start_idx == std::string::npos ) {
        return str_in;
    }
    start_idx += begin_enc_len;

    end_idx = str_in.find(end_enclosure, start_idx);
    if ( end_idx == std::string::npos ) {
        return str_in;
    }

    return str_in.substr(start_idx, end_idx - start_idx);
}

std::string strip_leading_char(const std::string &str_in, const char &char_strip) {
    const size_t start = str_in.find_first_not_of(char_strip);
    if (start == std::string::npos) { return ""; }
    return str_in.substr(start);
}

std::string strip_leading_spaces(const std::string &str_in) {
    return strip_leading_char(str_in, ' ');
}

std::string strip_following_spaces(const std::string &str_in) {
    const size_t end = str_in.find_last_not_of(' ');
    if (end == std::string::npos) { return ""; }
    return str_in.substr(0, end + 1);
}

std::string strip_l_and_f_spaces(const std::string &str_in) {
    std::string result = strip_leading_spaces(str_in);
    result = strip_following_spaces(result);
    return result;
}

std::vector<std::string> get_values_from_delimitered_string(const std::string &str_in, const std::string& value_dl) {
    std::vector<std::string> values{};
    std::string str_mod = strip_l_and_f_spaces(str_in);

    size_t cur_dl_idx = str_mod.find(value_dl);
    if (cur_dl_idx == std::string::npos) {
        values.push_back(str_mod);
    }
    const size_t value_dl_len = value_dl.length();
    while (cur_dl_idx != std::string::npos) {
        values.push_back(str_mod.substr(0, cur_dl_idx));
        str_mod=str_mod.substr(cur_dl_idx + value_dl_len);
        cur_dl_idx = str_mod.find(value_dl);
    }
    // last one which isn't closed by ,
    values.push_back(str_mod);
    return values;
}
