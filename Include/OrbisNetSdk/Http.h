/**
 * @file
 * @brief Sends HTTP requests.
 */
#pragma once
#include <string>
#include <utility>
#include <vector>

#include "OrbisNetSdk/Api.h"

/**
 * @defgroup http_api HTTP
 * @brief Sends HTTP requests.
 *
 * See @ref http for complete examples.
 * @{
 */

/** @brief The HTTP method of a request. */
enum OrbisNetHttpMethod : int32_t
{
    ORBISNET_HTTP_GET     = 0,
    ORBISNET_HTTP_POST    = 1,
    ORBISNET_HTTP_HEAD    = 2,
    ORBISNET_HTTP_OPTIONS = 3,
    ORBISNET_HTTP_PUT     = 4,
    ORBISNET_HTTP_DELETE  = 5,
    ORBISNET_HTTP_TRACE   = 6,
    ORBISNET_HTTP_CONNECT = 7,
    ORBISNET_HTTP_PATCH   = 8
};

/** @brief One request header. */
struct OrbisNetHttpHeader
{
    /** @brief The header's name. */
    const char* Name;

    /** @brief The header's value. */
    const char* Value;
};

/** @brief Describes a request for OrbisNetHttpSend(). Initialize it with `{}`. */
struct OrbisNetHttpRequest
{
    /** @brief One of #OrbisNetHttpMethod. */
    int32_t                   Method;

    /** @brief The full URL. Required. */
    const char*               Url;

    /** @brief An array of headers. Can be `nullptr` if #HeaderCount is `0`. Entries with a null name or value are skipped. */
    const OrbisNetHttpHeader* Headers;

    /** @brief The number of headers. */
    uint32_t                  HeaderCount;

    /** @brief The request body. Can be `nullptr` if #BodySize is `0`. */
    const void*               Body;

    /** @brief The size of the body in bytes. */
    uint64_t                  BodySize;

    /** @brief The timeout in microseconds. `0` uses the default of 30 seconds. */
    uint32_t                  TimeoutUsec;
};

/** @brief A response. Free it with OrbisNetHttpFreeResponse(). */
typedef struct OrbisNetHttpResponse_* OrbisNetHttpResponseHandle;

/**
 * @brief Sends a request and waits for the response.
 * @param Request The request to send.
 * @param OutResponse Receives the response, or `nullptr` if there is none.
 * @return `0` if the server answered, even with an error status such as 404. A negative value if a parameter is invalid or the request failed.
 */
ORBISNET_API int32_t     OrbisNetHttpSend(const OrbisNetHttpRequest* Request, OrbisNetHttpResponseHandle* OutResponse);

/**
 * @brief Returns the HTTP status code.
 * @param Response The response.
 * @return The status code, or `0` if @p Response is `nullptr`.
 */
ORBISNET_API int32_t     OrbisNetHttpGetStatus(OrbisNetHttpResponseHandle Response);

/**
 * @brief Returns the response body.
 * @param Response The response.
 * @param OutSize Receives the size in bytes. Can be `nullptr`.
 * @return The body, valid until you free the response. It is not null-terminated and can be `nullptr` if it is empty.
 */
ORBISNET_API const void* OrbisNetHttpGetBody(OrbisNetHttpResponseHandle Response, uint64_t* OutSize);

/**
 * @brief Returns the value of a response header.
 * @param Response The response.
 * @param Name The header's name. Upper and lower case don't matter.
 * @return The value, valid until you free the response, or `nullptr` if the header doesn't exist.
 */
ORBISNET_API const char* OrbisNetHttpGetHeader(OrbisNetHttpResponseHandle Response, const char* Name);

/**
 * @brief Frees a response.
 * @param Response The response. `nullptr` is ignored.
 */
ORBISNET_API void        OrbisNetHttpFreeResponse(OrbisNetHttpResponseHandle Response);

/** @brief C++ classes for HTTP requests. */
namespace OrbisNet::Http
{
    /** @brief The result of a request. Frees itself. It can be moved, but not copied. */
    class Response
    {
    public:
        /** @brief Creates an empty response. */
        Response() = default;

        /**
         * @brief Takes ownership of a C response.
         * @param InHandle The response to own. Can be `nullptr`.
         * @param InResult The result of OrbisNetHttpSend().
         */
        Response(OrbisNetHttpResponseHandle InHandle, int32_t InResult) : Handle(InHandle), Result(InResult) {}
        ~Response() { OrbisNetHttpFreeResponse(Handle); }

        Response(const Response&) = delete;
        Response& operator=(const Response&) = delete;

        /**
         * @brief Takes over another response.
         * @param Other The response to move from. It is empty afterwards.
         */
        Response(Response&& Other) noexcept : Handle(Other.Handle), Result(Other.Result)
        {
            Other.Handle = nullptr;
        }

        /**
         * @brief Frees this response and takes over another one.
         * @param Other The response to move from. It is empty afterwards.
         * @return This response.
         */
        Response& operator=(Response&& Other) noexcept
        {
            if (this != &Other)
            {
                OrbisNetHttpFreeResponse(Handle);
                Handle = Other.Handle;
                Result = Other.Result;
                Other.Handle = nullptr;
            }
            return *this;
        }

        /**
         * @brief Returns `0` if the server answered, otherwise a negative error code.
         * @return `0` if the server answered, otherwise a negative error code.
         */
        int32_t GetResult() const { return Result; }

        /**
         * @brief Returns `true` if the server answered, with any status code.
         * @return `true` if the server answered, with any status code.
         */
        bool    IsValid() const { return Handle != nullptr; }

        /**
         * @brief Returns the HTTP status code, or `0` if there is no response.
         * @return The HTTP status code, or `0` if there is no response.
         */
        int32_t GetStatus() const { return Handle ? OrbisNetHttpGetStatus(Handle) : 0; }

        /**
         * @brief Returns `true` if the status code is 200 to 299.
         * @return `true` if the status code is 200 to 299.
         */
        bool    IsOk() const { return GetStatus() >= 200 && GetStatus() < 300; }

        /**
         * @brief Returns a copy of the body, or an empty string.
         * @return A copy of the body, or an empty string.
         */
        std::string GetBody() const
        {
            uint64_t Size = 0;
            const void* Data = Handle ? OrbisNetHttpGetBody(Handle, &Size) : nullptr;
            return Data ? std::string(static_cast<const char*>(Data), static_cast<size_t>(Size)) : std::string();
        }

        /**
         * @brief Returns a response header.
         * @param Name The header's name. Upper and lower case don't matter.
         * @return The value, or an empty string if the header doesn't exist.
         */
        std::string GetHeader(const char* Name) const
        {
            const char* Value = Handle ? OrbisNetHttpGetHeader(Handle, Name) : nullptr;
            return Value ? std::string(Value) : std::string();
        }

    private:
        OrbisNetHttpResponseHandle Handle = nullptr;
        int32_t                    Result = 0;
    };

    /** @brief Builds and sends a request. The setters can be chained. */
    class Request
    {
    public:
        /**
         * @brief Creates a request.
         * @param InMethod The HTTP method.
         * @param InUrl The full URL.
         */
        Request(OrbisNetHttpMethod InMethod, std::string InUrl) : Method(InMethod), Url(std::move(InUrl)) {}

        /**
         * @brief Adds a header.
         * @param Name The header's name.
         * @param Value The header's value.
         * @return This request.
         */
        Request& SetHeader(std::string Name, std::string Value)
        {
            Headers.emplace_back(std::move(Name), std::move(Value));
            return *this;
        }

        /**
         * @brief Sets the body. It can contain binary data.
         * @param InBody The body.
         * @return This request.
         */
        Request& SetBody(std::string InBody)
        {
            Body = std::move(InBody);
            return *this;
        }

        /**
         * @brief Sets the timeout. The default is 8 seconds.
         * @param Microseconds The timeout in microseconds. `0` means 30 seconds.
         * @return This request.
         */
        Request& SetTimeout(uint32_t Microseconds)
        {
            TimeoutUsec = Microseconds;
            return *this;
        }

        /**
         * @brief Sends the request and waits for the response.
         * @return The response. Check Response::IsOk() before you use it.
         */
        Response Send() const
        {
            std::vector<OrbisNetHttpHeader> RawHeaders;
            RawHeaders.reserve(Headers.size());
            for (const auto& Header : Headers) RawHeaders.push_back({ Header.first.c_str(), Header.second.c_str() });

            OrbisNetHttpRequest Raw{};
            Raw.Method = Method;
            Raw.Url = Url.c_str();
            Raw.Headers = RawHeaders.data();
            Raw.HeaderCount = static_cast<uint32_t>(RawHeaders.size());
            Raw.Body = Body.data();
            Raw.BodySize = Body.size();
            Raw.TimeoutUsec = TimeoutUsec;

            OrbisNetHttpResponseHandle Handle = nullptr;
            const int32_t Result = OrbisNetHttpSend(&Raw, &Handle);
            return Response(Handle, Result);
        }

    private:
        OrbisNetHttpMethod                               Method;
        std::string                                      Url;
        std::vector<std::pair<std::string, std::string>> Headers;
        std::string                                      Body;
        uint32_t                                         TimeoutUsec = 8 * 1000 * 1000;
    };

    /**
     * @brief Sends a GET request and waits for the response.
     * @param Url The full URL.
     * @return The response.
     */
    inline Response Get(std::string Url)
    {
        return Request(ORBISNET_HTTP_GET, std::move(Url)).Send();
    }
}

/** @} */
