#ifndef SOCKETUTILS_H
#define SOCKETUTILS_H

#include <iostream>
#include <cstring>
#include <cerrno>
#include <cstdarg>
#include <cstdlib>

namespace SocketUtils{
	int create_server_socket(int port); // socket(), bind(), listen()

	// implementation into the header file since 
	// this is using a template. the compiler needs this here.
	template<typename... Args>
	inline void error_n_die(const std::string &fmt, Args... args){
	// when a function fails, it sets errno to a number inmediately. 
	// this number corresponds to a value on <cerrno>, it has to be saved and 
	// checked inmediately before another function modifies the value
	int errno_save = errno;

	std::cerr << "[FATAL] ";
	std::cerr << fmt << " ";
	(std::cerr << ... << args);

	if(errno_save != 0){
		std::cerr << " | OS Error: ";
		std::cerr << std::strerror(errno_save);
	}

	std::cerr << "\n";
	std::exit(EXIT_FAILURE);
	}
}

#endif
