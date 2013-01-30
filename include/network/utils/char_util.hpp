//  Copyright (c) 2012,2013 Rob J Meijer
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
#ifndef CPP_NETLIB_CHAR_UTIL_HPP
#define CPP_NETLIB_CHAR_UTIL_HPP
#include <string>
#include <ctime>

//The char_util template specializations are meant to hold character type specific code
//that can be used both from character-type achnostic generic templates and from all of the
//character hardcoded classes that will mostly simply use char_util<char>.
namespace network { namespace utils {
    template <typename CharType>    
    struct char_util; 
    template <>
    struct char_util<char> {
      //For anny code that needs to chop messages on the newline boundary, newline() returns newline for the given character type.
      std::char_traits<char>::int_type newline() { return '\n';}
      //A basic seperater in the chosen characer type consisting of space-colon-space.
      std::basic_string<char> sp_col_sp() { return " : "; }
      //Get an ISO string timestamp of the current day-time in the chosen character type.
      std::basic_string<char> iso_now() {
          time_t ctt = time(0);
          char mbstr[100];
          std::strftime(mbstr, 100, "%Y-%m-%dT%H:%M:%SZ", std::localtime(&ctt));
          return mbstr;
      };
      //Get a string timestamp of the current day-time in the chosen character type.
      std::basic_string<char> now() {
          return this->iso_now();
      }
      //For code that needs to chop up messages at unicode multi character boundaries, get the maximum multi character encoded character size.
      size_t max_char_len() {
         return 4;
      }
      //Determine, based on a max_char_len set of characters, if we can chop at the end of those max_char_len character without breaking
      //any multi-character encoded unicode character into pieces. This method should be uses when transporting unicode streams over 
      //multiple messages without creating incalid per-message unicode strings.
      //For CharType=char, the encoding that is assumed is UTF-8.
      bool can_truncate(char *data){ 
         char c2=data[2];
         if ((c2 & 0x80) == 0) {
            return true;
         }
         char c1=data[1];
         if (((c2 & 0xc0) == 0xc0) || ((c1 & 0xe0) == 0xe0)) {
            return false;
         }
         if (((c1 & 0xc0) == 0xc0) || ((c1 & 0x80) == 0)) {
           return true;
         }
         char c0=data[0];
         if ((c0 & 0xf0) == 0xf0) {
           return false;
         }
         return true;
      } 
    };
    //Note that wchar_t has no max_char_len() or can_truncate(..). wchar_t should never be used for unicode content. Its ambiguous
    //about encoding, and in C++11, thats what char16_t and char32_t are for.
    template <>
    struct char_util<wchar_t> {
     private:
      char_util<char> mBasechar_util;
     public:
      std::char_traits<wchar_t>::int_type newline() { return L'\n';}
      std::basic_string<wchar_t> sp_col_sp() { return L" : "; }
      size_t max_char_len() {
         return 1;
      }
      bool can_truncate(wchar_t *data){
         return true;
       }
      std::basic_string<wchar_t> iso_now() {
          std::string nowstring=mBasechar_util.now();
          std::wstring ws;
          ws.assign(nowstring.begin(), nowstring.end());
          return ws;
       };
      std::basic_string<wchar_t> now() {
          return this->iso_now();
      }
    };
    //Like char_util<char> but using 16 bit (UTF-16) characters.
    template <>
    struct char_util<char16_t> {
      private:
       char_util<char> mBasechar_util;
      public:
       std::char_traits<char16_t>::int_type newline() { return u'\n';}
       std::basic_string<char16_t> sp_col_sp() { return u" : "; }  
       std::basic_string<char16_t> iso_now() {
          std::string nowstring=mBasechar_util.now();
          std::basic_string<char16_t> ws;
          ws.assign(nowstring.begin(), nowstring.end());
          return ws;
       };
       std::basic_string<char16_t> now() {
          return this->iso_now();
       }
       size_t max_char_len() {
         return 2;
       }
       bool can_truncate(char16_t *data){
         //UTF-16
         if ((data[0] & 0xd800) == 0xd800) {
            return false;
         }
         return true;
       }
    };
    //Like char_util<char> but using 32 bit (UTF-32) characters.
    template <>
    struct char_util<char32_t> {
      private:
       char_util<char> mBasechar_util;
      public:
       std::char_traits<char32_t>::int_type newline() { return U'\n';}
       std::basic_string<char32_t> sp_col_sp() { return U" : "; }
       std::basic_string<char32_t> iso_now() {
          std::string nowstring=mBasechar_util.now();
          std::basic_string<char32_t> ws;
          ws.assign(nowstring.begin(), nowstring.end());
          return ws;
       };
       std::basic_string<char32_t> now() {
          return this->iso_now();
       }
       size_t max_char_len() {
         return 1;
       }
       bool can_truncate(char16_t *data){
         return true;
       }
    };
  }
}
#endif
