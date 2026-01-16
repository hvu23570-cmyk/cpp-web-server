#include <iostream>
#include <winsock2.h> // thư viện làm việc với socket
#include <ws2tcpip.h> // hỗ trợ xử lí địa chỉ IP 
#include <fstream>    // đọc nội dung file index.html 
#include <sstream>    // xử lí chuỗi dạng luồng
#include <string>

#pragma comment(lib, "ws2_32.lib") // link thư viện winsock

int main() {

    WSADATA wsaData; // cấu trúc lưu thông tin Winsock
    WSAStartup(MAKEWORD(2, 2), &wsaData); // khởi tạo Winsock version 2.2

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0); // tạo socket TCP (server)

    sockaddr_in address; // cấu trúc lưu địa chỉ server
    address.sin_family = AF_INET; // sử dụng IPv4
    address.sin_addr.s_addr = INADDR_ANY; // lắng nghe trên mọi IP của máy
    address.sin_port = htons(8080); // gắn port 8080

    bind(server_fd, (struct sockaddr*)&address, sizeof(address)); // gắn socket với IP + port
    listen(server_fd, 3); // bắt đầu lắng nghe kết nối

    std::cout << "Server dang chay tai http://localhost:8080\n";

    while (true) { // vòng lặp để server chạy liên tục

        SOCKET client_socket = accept(server_fd, NULL, NULL); // chấp nhận kết nối

        if (client_socket != INVALID_SOCKET) { // kiểm tra client kết nối thành công

            char buffer[1024] = {0}; // bộ đệm để nhận HTTP request
            recv(client_socket, buffer, 1024, 0); // nhận dữ liệu request

            std::ifstream file("index.html"); // mở file HTML
            std::stringstream ss;
            ss << file.rdbuf(); // đọc toàn bộ nội dung file
            std::string body = ss.str(); // nội dung HTML

            std::string response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html\r\n"
                "Content-Length: " + std::to_string(body.size()) +
                "\r\n\r\n" + body;

            send(client_socket, response.c_str(), response.size(), 0); // gửi response
            closesocket(client_socket); // đóng socket client
        }
    }

    closesocket(server_fd); // đóng socket server
    WSACleanup();           // giải phóng Winsock
    return 0;               
}
