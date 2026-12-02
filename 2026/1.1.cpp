import std;

auto main() -> int
{
	std::ifstream file("day1.txt", std::ios::binary);
	if (!file.is_open())
	{
		throw std::runtime_error{"Failed to read file."};
	}

	std::map<std::string, std::size_t> map;
	std::string str;

	while (std::getline(file, str))
	{
		if (!str.empty() && str.back() == '\r')
		{
			str.pop_back();
		}
		map[str]++;
	}

	std::vector<std::pair<std::string, std::size_t>> top3;
	top3.reserve(map.size());
	for (const auto &[key, count] : map)
	{
		top3.emplace_back(key, count);
	}

	auto comparator = [](const auto &lhs, const auto &rhs) -> bool
	{
		if (lhs.second != rhs.second)
		{
			return lhs.second > rhs.second;
		}
		return lhs.first < rhs.first;
	};
	std::partial_sort(top3.begin(), top3.begin() + 3, top3.end(), comparator);

	int res = 1;
	for (std::size_t i = 0; i < 3; ++i)
	{
		int val = std::stoi(top3[i].first);
		res *= val;
	}
	std::println("{}", res);

	return 0;
}
