#pragma once
#include <string>
#include <variant>
#include <map>
#include <sstream>
#include <vector>
#include "../external/nlohmann/json.hpp"
#include <filesystem>
#include <cstdlib>
#include <stdexcept>
#include <fstream>

namespace Database {
	using Value = std::variant<bool, int, float, std::string>;

	template <class T>
	concept Savable =
		std::same_as<T, std::string> ||
		std::same_as<T, float> ||
		std::same_as<T, bool> ||
		std::same_as<T, int>;





	class Container {
	private:
		std::map<std::string, Value> data;

	public:
		const std::map<std::string, Value>& getDatas() {
			return data;
		}

		template<Savable T>
		std::map<std::string, T> getConvertedDatas() {
			std::map<std::string, T> convertedData;

			for (auto pair : data)
			{
				T* value = nullptr;
				if (tryToGetValue(pair.first, value))
				{
					convertedData.insert(pair.first, (T)value);
				}
			}

			return convertedData;
		}

		bool tryToGetValue(std::string& key, Value*& value) {
			if (data.contains(key))
			{
				value = &data[key];
				return true;
			}
			else {
				return false;
			}
		}

		template<Savable T>
		bool tryToGetValue(std::string key, T*& value) {
			Value*& val = nullptr;
			if (!tryToGetValue(key, val) || val == nullptr)
				return false;

			std::visit([](const auto& item) {
				value = &item;
				}, *val);

			return true;
		}

		void setValue(const std::string& key, const Value& value) {
			data.insert_or_assign(key, value);
		}

		template<Savable T>
		void setValue(const std::string& key, T value) {
			setValue(key, Value(value));
		}

		void RemoveValue(std::string& key) {
			if (data.contains(key))
				data.erase(key);
		}
	};
}