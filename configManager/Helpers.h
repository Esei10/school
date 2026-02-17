#ifndef CONFIGMANAGER_HELPERS_H
#define CONFIGMANAGER_HELPERS_H
#include <string>
#include <vector>

std::string get_string_between_enclosures(const std::string& str_in,const std::string& start_enclosure,const std::string& end_enclosure);
std::string strip_leading_char(const std::string& str_in, const char& char_strip);
std::string strip_leading_spaces(const std::string& str_in);
std::string strip_following_spaces(const std::string& str_in);
std::string strip_l_and_f_spaces(const std::string& str_in);
std::vector<std::string> get_values_from_delimitered_string(const std::string& str_in, const std::string& value_dl);


#endif //CONFIGMANAGER_HELPERS_H
