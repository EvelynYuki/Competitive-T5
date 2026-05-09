#include <std_include.hpp>

#include "http.hpp"

namespace utils::http
{
	constexpr auto RESOLVE_TIMEOUT_MS = 10000;
	constexpr auto CONNECT_TIMEOUT_MS = 10000;
	constexpr auto SEND_TIMEOUT_MS = 15000;
	constexpr auto RECEIVE_TIMEOUT_MS = 30000;

	namespace
	{
		void throw_last_error(const std::string& msg)
		{
			DWORD err = GetLastError();
			throw std::runtime_error(msg + " (WinError: " + std::to_string(err) + ")");
		}

		DWORD query_status_code(HINTERNET request)
		{
			DWORD status = 0;
			DWORD size = sizeof(status);

			if (!WinHttpQueryHeaders(
				request,
				WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
				WINHTTP_HEADER_NAME_BY_INDEX,
				&status,
				&size,
				WINHTTP_NO_HEADER_INDEX))
			{
				throw_last_error("Failed to query HTTP status code");
			}

			return status;
		}

		parsed_url parse_https_url(const std::wstring& url)
		{
			URL_COMPONENTS parts{};
			parts.dwStructSize = sizeof(parts);

			wchar_t host[256]{};
			wchar_t path[2048]{};

			parts.lpszHostName = host;
			parts.dwHostNameLength = _countof(host);
			parts.lpszUrlPath = path;
			parts.dwUrlPathLength = _countof(path);

			if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts))
			{
				throw_last_error("WinHttpCrackUrl failed");
			}

			if (parts.nScheme != INTERNET_SCHEME_HTTPS)
			{
				throw std::runtime_error("Only HTTPS URLs are allowed");
			}

			return
			{
				parts.lpszHostName,
				parts.lpszUrlPath,
				parts.nPort
			};
		}

		win_http_handle create_session()
		{
			win_http_handle session(
				WinHttpOpen(L"Competitive-T5/1.0",
					WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
					WINHTTP_NO_PROXY_NAME,
					WINHTTP_NO_PROXY_BYPASS,
					0)
			);

			if (!session.get())
			{
				throw_last_error("WinHttpOpen failed");
			}

			if (!WinHttpSetTimeouts(
				session.get(),
				RESOLVE_TIMEOUT_MS,
				CONNECT_TIMEOUT_MS,
				SEND_TIMEOUT_MS,
				RECEIVE_TIMEOUT_MS))
			{
				throw_last_error("WinHttpSetTimeouts failed");
			}

			return session;
		}

		win_http_handle create_request(HINTERNET session, const parsed_url& url)
		{
			win_http_handle connect(
				WinHttpConnect(session, url.host.c_str(), url.port, 0)
			);

			if (!connect.get())
			{
				throw_last_error("WinHttpConnect failed");
			}

			win_http_handle request(
				WinHttpOpenRequest(connect.get(),
					L"GET",
					url.path.c_str(),
					nullptr,
					WINHTTP_NO_REFERER,
					WINHTTP_DEFAULT_ACCEPT_TYPES,
					WINHTTP_FLAG_SECURE)
			);

			if (!request.get())
			{
				throw_last_error("WinHttpOpenRequest failed");
			}

			return request;
		}

		void send_request(HINTERNET request)
		{
			if (!WinHttpSendRequest(request,
				WINHTTP_NO_ADDITIONAL_HEADERS,
				0,
				WINHTTP_NO_REQUEST_DATA,
				0,
				0,
				0))
			{
				throw_last_error("WinHttpSendRequest failed");
			}

			if (!WinHttpReceiveResponse(request, nullptr))
			{
				throw_last_error("WinHttpReceiveResponse failed");
			}

			DWORD status = query_status_code(request);
			if (status < 200 || status >= 300)
			{
				throw std::runtime_error("HTTP request failed with status: " + std::to_string(status));
			}
		}

		std::string read_response(HINTERNET request)
		{
			constexpr size_t MAX_RESPONSE_SIZE = 10 * 1024 * 1024;

			std::string result;
			DWORD size = 0;

			while (true)
			{
				if (!WinHttpQueryDataAvailable(request, &size))
				{
					throw_last_error("WinHttpQueryDataAvailable failed");
				}

				if (size == 0)
				{
					break;
				}

				if (result.size() + size > MAX_RESPONSE_SIZE)
				{
					throw std::runtime_error("Response exceeded maximum allowed size");
				}

				std::vector<char> buffer(size);
				DWORD downloaded = 0;

				if (!WinHttpReadData(request, buffer.data(), size, &downloaded))
				{
					throw_last_error("WinHttpReadData failed");
				}

				result.append(buffer.data(), downloaded);
			}

			return result;
		}
	}

	std::string get_data(const std::wstring& url)
	{
		auto parsed = parse_https_url(url);
		auto session = create_session();
		auto request = create_request(session.get(), parsed);

		send_request(request.get());
		return read_response(request.get());
	}

	std::string get_cache_buster()
	{
		return "?" + std::to_string(
			std::chrono::duration_cast<std::chrono::nanoseconds>(
				std::chrono::system_clock::now().time_since_epoch()).count());
	}
}
