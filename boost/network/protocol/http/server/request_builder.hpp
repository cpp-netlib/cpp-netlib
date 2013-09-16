// Copyright 2009 (c) Dean Michael Berris <mikhailberis@gmail.com>
// Copyright 2009 (c) Tarroo, Inc.
// Adapted from Christopher Kholhoff's Boost.Asio Example, released under
// the Boost Software License, Version 1.0. (See acccompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef BOOST_NETWORK_HTTP_SERVER_REQUEST_BUILDER_HPP_
#define BOOST_NETWORK_HTTP_SERVER_REQUEST_BUILDER_HPP_

#include <list>
#include <boost/network/protocol/http/request_parser.hpp>
#include <boost/network/protocol/http/request.hpp>
#include <boost/network/protocol/http/response.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/algorithm/string/case_conv.hpp>

namespace boost { namespace network { namespace http {

    template <class Tag>
    struct request_builder {
        typedef basic_request<Tag> request_type;
        typedef basic_response<Tag> response_type;
        
        enum state_t { NEED_MORE_DATA, COMPLETE, WAIT_FOR_ANOTHER_REQUEST, BAD_REQUEST };
        
        request_builder(std::string const source, short unsigned int const source_port)
        : state_(NEED_MORE_DATA)
        , content_length_()
        , headers_complete_()
        {
            request_.source = source;
            request_.source_port = source_port;
        }
        
        state_t state() {
            return state_;
        }
        
        request_type& request() {
            return request_;
        }
        
        response_type& response() {
            return response_;
        }
        
        template <typename InputIterator>
        InputIterator consume_buffer(InputIterator begin, InputIterator const end) {
            assert(state_ == NEED_MORE_DATA);

            if(headers_complete_) {
                return parse_body(begin, end);
            } else {
                InputIterator new_start = parse_headers(begin, end);
                
                if(headers_complete_ && state_ == NEED_MORE_DATA) {
                    return parse_body(new_start, end); 
                } else {
                    return new_start;
                }
            }
        }

        private:      
        struct is_content_length {
            template <class Header>
            bool operator()(Header const & header) {
                return boost::to_lower_copy(header.name) == "content-length";
            }
        };
        
        struct is_connection_close {
            template <class Header>
            bool operator()(Header const & header) {
                return boost::to_lower_copy(header.name) == "connection"
                    && boost::to_lower_copy(header.value) == "close";
            }
        };
        
        inline bool connection_close() {
            typename std::vector<typename request_header<Tag>::type >::iterator it =
                std::find_if(
                    request_.headers.begin(), 
                    request_.headers.end(),
                    is_connection_close()
                    );
            return it != request_.headers.end();
        }
        
        inline bool to_keep_alive() {
            return request_.http_version_major == 1 && request_.http_version_minor == 1;
        }
        
        inline state_t is_complete() {
            if (to_keep_alive()) {
                if (connection_close()) {
                    return COMPLETE;
                } else {
                    return WAIT_FOR_ANOTHER_REQUEST;
                }
            } else {
                return COMPLETE;
          }
        }

        template <typename InputIterator>
        InputIterator parse_headers(InputIterator begin, InputIterator end) {
            boost::tribool done;
            InputIterator new_start;
            tie(done, new_start) = parser_.parse_headers(request_, begin, end);
            if (done) {
                headers_complete_ = true;

                if (request_.method[0] == 'P') {
                    // look for the content-length header
                    typename std::vector<typename request_header<Tag>::type >::iterator it = 
                    std::find_if(
                        request_.headers.begin(), 
                        request_.headers.end(),
                        is_content_length()
                        );
                    if (it == request_.headers.end()) {
                        state_ = BAD_REQUEST;
                        return new_start;
                    }

                    try {
                        content_length_ = boost::lexical_cast<size_t>(it->value);
                    } catch (...) {
                        state_ = BAD_REQUEST;
                        return new_start;
                    }

                    if (content_length_ != 0) {
                        if (new_start != end) {
                            request_.body.append(new_start, end);
                            content_length_ -= std::distance(new_start, end);
                        }
                        if (content_length_ > 0) {
                            state_ = is_complete();
                        }
                    } else {
                        state_ = is_complete();
                    }

                } else {
                    state_ = is_complete();
                }
            } else if (!done) {
                state_ = BAD_REQUEST;
            }

            return new_start;
            
            // TODO Log the error?
        }

        template <typename InputIterator>
        InputIterator parse_body(InputIterator begin, InputIterator end) {
            content_length_ -= std::distance(begin, end);

            if (content_length_ == 0) {
                request_.body.append(begin, end);
                state_ = is_complete();
                return end;
            }

            InputIterator const new_start = begin + content_length_;
            request_.body.append(begin, end);
            return new_start;

            // TODO Log the error?
        }

        typedef basic_request_parser<Tag> request_parser;
        request_parser parser_;
        request_type request_;
        response_type response_;
        state_t state_;
        size_t content_length_;
        bool headers_complete_;
    };
     
    template <class Tag>
    struct request_builder_list {
        typedef typename std::list< request_builder<Tag> >::value_type value_type;
        typedef typename std::list< request_builder<Tag> >::reference reference;
        
        void set_source(std::string address, short unsigned int port) {
            source_ = address;
            source_port_ = port;
        }
        
        reference current() {
            return list_.back();
        }
        
        reference get_new() {
            list_.push_back(get_builder());
            return list_.back();
        }
        
        private:
        std::list< request_builder<Tag> > list_;
        
        std::string source_;
        short unsigned int source_port_;
        
        value_type get_builder() {
            return value_type(source_, source_port_);
        }
    };

} // namespace http

} // namespace network

} // namespace boost

#endif // BOOST_NETWORK_HTTP_SERVER_REQUEST_BUILDER_HPP_
