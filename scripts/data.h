#pragma once
#include <iostream>
#include <string>
#include <map>
#include <variant>
#include <concepts>

namespace Database {
	using Value = std::variant<bool, int, float, std::string>;

	template <class T>
	concept Savable =
		std::same_as<T, std::string> ||
		std::same_as<T, float> ||
		std::same_as<T, bool> ||
		std::same_as<T, int>;

	class DataContainer {
	private:
		static DataContainer* instance;

		std::map<std::string, Value> data;

	public:
		DataContainer() {
			if (instance != nullptr)
			{
				delete this;
				return;
			}

			instance = this;
		}

		static DataContainer* getInstance() {
			return instance;
		}



		bool tryGetValue(std::string& key, Value*& value) {
			if (data.contains(key))
			{
				value = &data[key];
				return 1;
			}
			else
			{
				return 0;
			}
		}

		template <Savable T>
		void setValue(std::string& key, T value) {
			setValue(key, Value(value));
		}

		void setValue(const std::string& key, Value value) {
			data.insert_or_assign(key, value);
		}

		const std::map<std::string, Value>& getDatas() {
			return data;
		}
	};
}