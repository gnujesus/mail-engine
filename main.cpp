#include <iostream>
#include <mutex>
#include <sys/socket.h>
#include <netinet/in.h>
#include "src/core/SocketUtils.h"

int main(){
	// using IPPROTO_TCP to be verbose. You can set 0 and the compiler will automatically select the 
	// protocol that suites the args before.
	// auto sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	SocketUtils::error_n_die("Error on port ", 8080, " | An error has ocurred on the port 8080 and we dont know why");

	return 0;
}
