#pragma once

namespace utils::http
{
	class win_http_handle
	{
	public:
		explicit win_http_handle(HINTERNET h = nullptr) : h_(h) {}
		~win_http_handle() { if (h_) WinHttpCloseHandle(h_); }

		win_http_handle(const win_http_handle&) = delete;
		win_http_handle& operator=(const win_http_handle&) = delete;

		win_http_handle(win_http_handle&& other) noexcept : h_(other.h_)
		{
			other.h_ = nullptr;
		}

		win_http_handle& operator=(win_http_handle&& other) noexcept
		{
			if (this != &other)
			{
				if (h_) WinHttpCloseHandle(h_);
				h_ = other.h_;
				other.h_ = nullptr;
			}
			return *this;
		}

		HINTERNET get() const { return h_; }

	private:
		HINTERNET h_;
	};

	struct parsed_url
	{
		std::wstring host;
		std::wstring path;
		INTERNET_PORT port;
	};

	std::string get_data(const std::wstring& url);
	std::string get_cache_buster();
}
