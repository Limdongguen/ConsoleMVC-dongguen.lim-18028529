#include "repository/OrderRepository.h"
#include <ctime>
#include <sstream>
#include <iomanip>

std::string OrderRepository::generateOrderId() {
    auto t = std::time(nullptr);
    struct tm tm_buf;
#ifdef _WIN32
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    std::ostringstream oss;
    oss << "ORD-";
    oss << std::put_time(&tm_buf, "%Y%m%d");
    oss << "-" << std::setw(4) << std::setfill('0') << orderSeq_++;
    return oss.str();
}

void OrderRepository::add(const Order& order) {
    orders_.push_back(order);
}

std::vector<Order> OrderRepository::findAll() const {
    return orders_;
}

std::optional<Order> OrderRepository::findById(const std::string& orderId) const {
    for (const auto& o : orders_)
        if (o.orderId == orderId) return o;
    return std::nullopt;
}

std::vector<Order> OrderRepository::findByStatus(OrderStatus status) const {
    std::vector<Order> result;
    for (const auto& o : orders_)
        if (o.status == status) result.push_back(o);
    return result;
}

bool OrderRepository::updateStatus(const std::string& orderId, OrderStatus newStatus) {
    for (auto& o : orders_) {
        if (o.orderId == orderId) { o.status = newStatus; return true; }
    }
    return false;
}

int OrderRepository::countByStatus(OrderStatus status) const {
    int n = 0;
    for (const auto& o : orders_) if (o.status == status) ++n;
    return n;
}

int OrderRepository::countExceptRejected() const {
    int n = 0;
    for (const auto& o : orders_) if (o.status != OrderStatus::REJECTED) ++n;
    return n;
}
