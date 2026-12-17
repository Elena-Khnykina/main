#include <iostream>
#include <string>
#include <vector>

long long sumValues(const std::vector<int>& values) {
    long long sum = 0;
    for (int value : values) sum += value;
    return sum;
}
std::size_t countNegative(const std::vector<int>& values) {
    std::size_t count = 0;
    for (int value : values) if (value < 0) ++count;
    return count;
}

std::vector<int> selectPositive(const std::vector<int>& values) {
    std::vector<int> result;
    for (int value : values) if (value > 0) result.push_back(value);
    return result;
}

std::vector<std::string> splitTokens(const std::string& data) {
    std::vector<std::string> tokens;
    if (data.empty()) return tokens;
    std::size_t start = 0;
    while (true) {
        std::size_t separator = data.find('|', start);
        tokens.push_back(data.substr(
            start,
            separator == std::string::npos ? std::string::npos
                                           : separator - start));
        if (separator == std::string::npos) break;
        start = separator + 1;
    }
    return tokens;
}

int main() {

    int count = 0;
    std::cout << "Number of elements: ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid element count\n";
        return 1;
    }
    std::vector<int> values;
    for (int i = 0; i < count; ++i) {
        int v = 0;
        if (!(std::cin >> v)) { std::cerr << "Invalid element\n"; return 1; }
        values.push_back(v);
    }
    std::cout << "Size: " << values.size() << '\n';

    std::cout << "Sum: " << sumValues(values) << '\n';
    std::cout << "Negative: " << countNegative(values) << '\n';

    std::vector<int> pos = selectPositive(values);
    std::cout << "Positive:";
    for (int v : pos) std::cout << ' ' << v;
    std::cout << '\n';

    auto tokens = splitTokens("1||2|");
    std::cout << "Tokens (" << tokens.size() << "):";
    for (const auto& t : tokens) std::cout << " [" << t << ']';
    std::cout << '\n';
    
    std::cout << "First after value-for: " << values.front() << '\n';
    for (int& v : values) v = 0;     
    std::cout << "First after ref-for: "   << values.front() << '\n';
    return 0;
}