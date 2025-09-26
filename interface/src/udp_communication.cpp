#include "udp_communication.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <cstring>
#include <iostream>
#include <thread>
#include <chrono>

namespace Communication {

UdpCommunicator::UdpCommunicator(int local_port, const std::string& remote_host, int remote_port)
    : socket_fd_(-1), local_port_(local_port), remote_host_(remote_host), remote_port_(remote_port),
      running_(false), connected_(false) {
}

UdpCommunicator::~UdpCommunicator() {
    stop();
}

bool UdpCommunicator::start() {
    // 创建UDP socket
    socket_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd_ < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }

    // 设置socket选项
    int opt = 1;
    if (setsockopt(socket_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "Failed to set socket options" << std::endl;
        close(socket_fd_);
        return false;
    }
    
    // 设置socket为非阻塞模式，避免退出时卡住
    int flags = fcntl(socket_fd_, F_GETFL, 0);
    if (flags < 0) {
        std::cerr << "Failed to get socket flags" << std::endl;
        close(socket_fd_);
        return false;
    }
    if (fcntl(socket_fd_, F_SETFL, flags | O_NONBLOCK) < 0) {
        std::cerr << "Failed to set socket to non-blocking" << std::endl;
        close(socket_fd_);
        return false;
    }

    // 绑定本地地址
    struct sockaddr_in local_addr;
    std::memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = INADDR_ANY;
    local_addr.sin_port = htons(local_port_);

    if (bind(socket_fd_, (struct sockaddr*)&local_addr, sizeof(local_addr)) < 0) {
        std::cerr << "Failed to bind socket to port " << local_port_ << std::endl;
        close(socket_fd_);
        return false;
    }

    running_.store(true);
    connected_.store(true);
    
    // 启动接收线程
    receive_thread_ = std::thread(&UdpCommunicator::receive_loop, this);
    
    std::cout << "UDP communicator started on port " << local_port_ << std::endl;
    return true;
}

void UdpCommunicator::stop() {
    running_.store(false);
    connected_.store(false);
    
    // 先关闭socket，这会让接收线程更快退出
    if (socket_fd_ >= 0) {
        shutdown(socket_fd_, SHUT_RDWR);
    }
    
    // 等待接收线程退出，但设置超时
    if (receive_thread_.joinable()) {
        // 给线程一些时间优雅退出
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        receive_thread_.join();
    }
    
    if (socket_fd_ >= 0) {
        close(socket_fd_);
        socket_fd_ = -1;
    }
}

bool UdpCommunicator::send(const std::string& data) {
    if (!connected_.load() || remote_host_.empty() || remote_port_ == 0) {
        return false;
    }

    struct sockaddr_in remote_addr;
    std::memset(&remote_addr, 0, sizeof(remote_addr));
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(remote_port_);
    
    if (inet_pton(AF_INET, remote_host_.c_str(), &remote_addr.sin_addr) <= 0) {
        std::cerr << "Invalid remote address: " << remote_host_ << std::endl;
        return false;
    }

    ssize_t sent_bytes = sendto(socket_fd_, data.c_str(), data.length(), 0,
                               (struct sockaddr*)&remote_addr, sizeof(remote_addr));
    
    return sent_bytes == static_cast<ssize_t>(data.length());
}

void UdpCommunicator::set_receive_callback(std::function<void(const std::string&)> callback) {
    receive_callback_ = callback;
}

void UdpCommunicator::receive_loop() {
    char buffer[4096];
    struct sockaddr_in sender_addr;
    socklen_t sender_len = sizeof(sender_addr);
    
    while (running_.load()) {
        ssize_t received_bytes = recvfrom(socket_fd_, buffer, sizeof(buffer) - 1, 0,
                                        (struct sockaddr*)&sender_addr, &sender_len);
        
        if (received_bytes > 0) {
            buffer[received_bytes] = '\0';
            std::string message(buffer, received_bytes);
            
            if (receive_callback_) {
                receive_callback_(message);
            }
        } else if (received_bytes < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                // 非阻塞模式下没有数据可读，短暂休眠后继续
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                continue;
            } else if (running_.load()) {
                // 其他错误且仍在运行状态
                std::cerr << "Error receiving data: " << strerror(errno) << std::endl;
                break;
            }
        }
    }
}

// SimulatorCommunicator implementation
SimulatorCommunicator::SimulatorCommunicator(int local_port, const std::string& controller_host, int controller_port)
    : UdpCommunicator(local_port, controller_host, controller_port) {
}

bool SimulatorCommunicator::send_simulation_state(const std::string& serialized_state) {
    return send(serialized_state);
}

void SimulatorCommunicator::set_control_callback(std::function<void(const std::string&)> callback) {
    set_receive_callback(callback);
}

// ControllerCommunicator implementation
ControllerCommunicator::ControllerCommunicator(int local_port, const std::string& simulator_host, int simulator_port)
    : UdpCommunicator(local_port, simulator_host, simulator_port) {
}

bool ControllerCommunicator::send_control_command(const std::string& serialized_command) {
    return send(serialized_command);
}

void ControllerCommunicator::set_simulation_callback(std::function<void(const std::string&)> callback) {
    set_receive_callback(callback);
}

} // namespace Communication