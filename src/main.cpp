

#include <vector>
#include <iostream>

#include <kd_tree.hpp>
#include <asio_tcp_echo.hpp>

#include <boost/beast.hpp>
#include <boost/asio.hpp>

using tcp = boost::asio::ip::tcp;

int main() {
    // KD 树相关
    std::vector<double> data_list{ 1.2, 3.3 };
    auto res = KDTree::CalVariance(data_list);
    std::cout << res << std::endl;

    try {
        boost::asio::io_context io_context;
        short port = 8888;
        TcpServer server(io_context, port);
        server.do_accept();

        std::cout << "Echo server listening on port " << port << "...\n";
        io_context.run();  // 启动事件循环
    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }
    return 0;
}

