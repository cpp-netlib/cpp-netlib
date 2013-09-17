// Copyright 2009 (c) Dean Michael Berris <mikhailberis@gmail.com>
// Copyright 2009 (c) Tarroo, Inc.
// Adapted from Christopher Kholhoff's Boost.Asio Example, released under
// the Boost Software License, Version 1.0. (See acccompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef BOOST_NETWORK_HTTP_SERVER_SYNC_CONNECTION_HPP_
#define BOOST_NETWORK_HTTP_SERVER_SYNC_CONNECTION_HPP_

#ifndef BOOST_NETWORK_HTTP_SERVER_CONNECTION_BUFFER_SIZE
#define BOOST_NETWORK_HTTP_SERVER_CONNECTION_BUFFER_SIZE 1024uL
#endif

#include <boost/enable_shared_from_this.hpp>
#include <boost/network/protocol/http/request_parser.hpp>
#include <boost/network/protocol/http/request.hpp>
#include <boost/network/protocol/http/response.hpp>
#include <boost/network/protocol/http/server/request_builder.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/buffer.hpp>
#include <boost/asio/write.hpp>
#include <boost/asio/read.hpp>
#include <boost/asio/strand.hpp>
#include <boost/asio/placeholders.hpp>
#include <boost/asio/deadline_timer.hpp>
#include <boost/array.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/algorithm/string/case_conv.hpp>
#include <boost/bind.hpp>

namespace boost { namespace network { namespace http {

    template <class Tag, class Handler>
    struct sync_connection : boost::enable_shared_from_this<sync_connection<Tag,Handler> > {
        sync_connection(boost::asio::io_service & service, Handler & handler,
                        const boost::posix_time::seconds keepalive_timeout)
        : service_(service)
        , handler_(handler)
        , socket_(service_)
        , wrapper_(service_)
        , timeout_timer_(service_)
        , keepalive_timeout_(keepalive_timeout)
        {
        }

        boost::asio::ip::tcp::socket & socket() {
            return socket_;
        }

        void start() {
            // This is HTTP so we really want to just
            // read and parse a request that's incoming
            // and then pass that request object to the
            // handler_ instance.
            //
            using boost::asio::ip::tcp;
            boost::system::error_code option_error;
            
            builder_list_.set_source(socket_.remote_endpoint().address().to_string(),
                                     socket_.remote_endpoint().port());
            builder_list_.get_new();

            timeout_timer_.expires_from_now(keepalive_timeout_);
            timeout_timer_.async_wait(
                boost::bind(
                    &sync_connection<Tag,Handler>::handle_close,
                    this->shared_from_this(),
                    boost::asio::placeholders::error
                ));

            socket_.set_option(tcp::no_delay(true), option_error);
            if (option_error) handler_.log(boost::system::system_error(option_error).what());
            socket_.async_read_some(
                boost::asio::buffer(buffer_),
                wrapper_.wrap(
                    boost::bind(
                        &sync_connection<Tag,Handler>::handle_read,
                        this->shared_from_this(),
                        boost::asio::placeholders::error,
                        boost::asio::placeholders::bytes_transferred
                        )
                    )
                );
        }

        private:
        boost::asio::io_service & service_;
        Handler & handler_;
        boost::asio::ip::tcp::socket socket_;
        boost::asio::io_service::strand wrapper_;
        boost::asio::deadline_timer timeout_timer_;
        const boost::posix_time::seconds keepalive_timeout_;

        typedef boost::array<char,BOOST_NETWORK_HTTP_SERVER_CONNECTION_BUFFER_SIZE> buffer_type;
        buffer_type buffer_;

        request_builder_list<Tag> builder_list_;
        typedef typename request_builder_list<Tag>::value_type request_builder_type;

        void handle_residual_buffer(buffer_type::iterator begin, buffer_type::iterator end,
                                    request_builder_type & request) {         
            BOOST_ASSERT(begin != end);

            buffer_type::iterator new_start = request.consume_buffer(begin, end);

            switch (request.state()) {
                case request_builder_type::COMPLETE:
                {
                    timeout_timer_.cancel();

                    handler_(request.request(), request.response());
                    boost::asio::async_write(
                        socket_,
                        request.response().to_buffers(),
                        wrapper_.wrap(
                            boost::bind(
                                &sync_connection<Tag,Handler>::handle_close,
                                this->shared_from_this(),
                                boost::asio::placeholders::error
                            )
                        )
                    );
                    break;
                }
                case request_builder_type::WAIT_FOR_ANOTHER_REQUEST:
                {
                    handler_(request.request(), request.response());
                    boost::asio::async_write(
                        socket_,
                        request.response().to_buffers(),
                        wrapper_.wrap(
                            boost::bind(
                                &sync_connection<Tag,Handler>::handle_write,
                                this->shared_from_this(),
                                boost::asio::placeholders::error,
                                boost::asio::placeholders::bytes_transferred
                            )
                        )
                    );

                    request_builder_type & new_request = builder_list_.get_new();

                    if (new_start != end) {
                        handle_residual_buffer(new_start, end, new_request);
                    } else {
                        socket_.async_read_some(
                        boost::asio::buffer(buffer_),
                        wrapper_.wrap(
                            boost::bind(
                                &sync_connection<Tag,Handler>::handle_read,
                                this->shared_from_this(),
                                boost::asio::placeholders::error,
                                boost::asio::placeholders::bytes_transferred
                                )
                            )
                        );
                    }
                    break;
                }
                case request_builder_type::NEED_MORE_DATA:
                {
                    socket_.async_read_some(
                    boost::asio::buffer(buffer_),
                    wrapper_.wrap(
                        boost::bind(
                            &sync_connection<Tag,Handler>::handle_read,
                            this->shared_from_this(),
                            boost::asio::placeholders::error,
                            boost::asio::placeholders::bytes_transferred
                            )
                        )
                    );
                    break;
                }
                case request_builder_type::BAD_REQUEST:
                {
                    // TODO Log the error?
                    BOOST_ASSERT(true);
                    break;
                }
            }
        }

        void handle_read(boost::system::error_code const &ec, size_t bytes_transferred) {
            if (!ec) {
                if (timeout_timer_.expires_from_now(keepalive_timeout_) != 1) {
                    return;
                }

                timeout_timer_.async_wait(
                boost::bind(
                    &sync_connection<Tag,Handler>::handle_close,
                    this->shared_from_this(),
                    boost::asio::placeholders::error
                ));

                request_builder_type & current_request = builder_list_.current();
                buffer_type::iterator buffer_end = buffer_.data() + bytes_transferred;
                buffer_type::iterator new_start = current_request.consume_buffer(buffer_.data(), buffer_end);

                switch (current_request.state()) {
                     case request_builder_type::NEED_MORE_DATA:
                     {
                         socket_.async_read_some(
                             boost::asio::buffer(buffer_),
                             wrapper_.wrap(
                                 boost::bind(
                                     &sync_connection<Tag,Handler>::handle_read,
                                     this->shared_from_this(),
                                     boost::asio::placeholders::error,
                                     boost::asio::placeholders::bytes_transferred
                                     )
                                 )
                             );
                         break;
                     }
                     case request_builder_type::COMPLETE:
                     {
                         timeout_timer_.cancel();

                         handler_(current_request.request(), current_request.response());
                         boost::asio::async_write(
                             socket_,
                             current_request.response().to_buffers(),
                             wrapper_.wrap(
                                boost::bind(
                                   &sync_connection<Tag,Handler>::handle_close,
                                   this->shared_from_this(),
                                   boost::asio::placeholders::error
                                   )
                              )
                         );
                         break;
                     }
                     case request_builder_type::WAIT_FOR_ANOTHER_REQUEST:
                     {
                         handler_(current_request.request(), current_request.response()); 
                         boost::asio::async_write(
                             socket_,
                             current_request.response().to_buffers(),
                             wrapper_.wrap(
                                boost::bind(
                                   &sync_connection<Tag,Handler>::handle_write,
                                   this->shared_from_this(),
                                   boost::asio::placeholders::error,
                                   boost::asio::placeholders::bytes_transferred
                                   )
                             )
                         );

                         request_builder_type & new_request = builder_list_.get_new();

                         if (new_start != buffer_end) {
                             handle_residual_buffer(new_start, buffer_end, new_request);
                         } else {
                             socket_.async_read_some(
                                 boost::asio::buffer(buffer_),
                                 wrapper_.wrap(
                                     boost::bind(
                                         &sync_connection<Tag,Handler>::handle_read,
                                         this->shared_from_this(),
                                             boost::asio::placeholders::error,
                                             boost::asio::placeholders::bytes_transferred
                                     )
                                 )
                             );
                         }
                         break;
                     }
                     case request_builder_type::BAD_REQUEST:
                         // TODO Log the error?
                         BOOST_ASSERT(true);
                         break;
                }
            }
            // TODO Log the error?
        }

        void handle_write(boost::system::error_code const & ec, size_t bytes_transferred) {
        }

        void handle_close(boost::system::error_code const & ec) {
            if (ec != boost::asio::error::operation_aborted) {
                using boost::asio::ip::tcp;
                boost::system::error_code ignored_ec;
                socket_.shutdown(tcp::socket::shutdown_receive, ignored_ec);
            }
        }
    };


} // namespace http

} // namespace network

} // namespace boost

#endif // BOOST_NETWORK_HTTP_SERVER_SYNC_CONNECTION_HPP_
