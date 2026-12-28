# Changelog

## [Unreleased]

- Support for Arduino core 4.0 (ESP-IDF 6, Mbed TLS 4) (#10)
- The key was used uninitialized while creating a self-signed certificate with ESP-IDF 5 (#10)
- The server could hang on a request with long headers (#11)
- Possible crash if the client disconnected while its request was handled (#12)
- The server could hang if a client didn't send the whole request body; `requestAborted()` tells a handler (#13)
- Websockets: crash when a client disappeared, pings broke the connection, wrong status when closing (#14)
- Websockets: the first message was lost if it arrived quickly (#16)
- An idle keep-alive connection is closed if its place or memory is needed for a new client (#9)
- Uploads and forms could be corrupted when the body arrived in pieces (#15)
- A form with a negative or too large `Content-Length` could crash the server
- A `ResourceNode` with method `HTTPS_METHOD_ANY` handles requests with any method
- REST-API example: uses ArduinoJson 7 (#8)

## [v1.1.1](https://github.com/jackjansen/esp32_idf5_https_server/tree/master)

- Addressed issues with esp32-arduino-core v3 and esp-idf 5.0

## [v1.1.0](https://github.com/jackjansen/esp32_idf5_https_server/tree/master)

- Compatible with ESP-IDF 5.0
- Use esp-tls in stead of openssl

## [v1.0.0](https://github.com/fhessel/esp32_https_server/releases/tag/v1.0.0)

New functionality:

* #78: Control keep-alive behavior by calling `res->setHeader("Connection", "close")`
* #77: Normalize header names
* #72: Support for body parsers. See the [HTML Forms example](examples/HTML-Forms/HTML-Forms.ino) for usage
* #71: `HTTPRequest` supports `getClientIP()`
* #65: New interface to request and path parameters. Allows iterating over path parameters to retrive multi-value parameters

Bug fixes:

* #69: Treat `+` correctly during URL decoding

Breaking changes:

* HTTP header names are normalized for requests and responses: Each header name starts with a capital letter, all letters after a non-printable character are also capitalized, all other letters are converted to lower case.
   * If you want to retrieve header values:
      * Use `Connection` instead of `connection`
      * Use `Content-Type` instead of `CONTENT-TYPE`
* Interface to Request and URL parameters has changed
   * Former *request paremters* are now called *query parameters*
      * `ResourceParameters::getRequestParameterInt()` does no longer exist. Use `std::atoi(str.c_str())`
      * `ResourceParameter::isRequestParameterSet()` is now `ResourceParameter::isQueryParameterSet()`
      * `std::string ResourceParameter::getRequestParameter(std::string const &name)` is replaced by `bool ResourceParameter::getQueryParameter(std::string const &name, std::string &val)`
         * The return value reflects whether a request parameter was specified. The request parameter value is written to the second argument.
         * See issue #62 for mor details
      * `getQueryParameter()` will return the first occurence of a parameter with a given name (that did not change). You can access additional parameter values using the new `ResourceParameters::beginQueryParameters()` and `ResourceParameters::endQueryParameters()` functions (for a URL like `/?foo=bar&foo=baz` this will yield `(foo, bar)` and `(foo, baz)`.
   * Former *URL parameters* are now called *path parameters*
      * `ResourceParameters::getUrlParameterInt()` does no longer exist. Use `std::atoi(str._cstr())`
      * `std::string ResourceParameter::getURLParameter(std::string const &name)` is now `std::string ResourceParameter::getPathParameter(std::string const &name)`
      * `uint8_t HTTPNode::getUrlParamCount()` is now `size_t HTTPNode::getPathParamCount()`

## [v0.3.1](https://github.com/fhessel/esp32_https_server/releases/tag/v0.3.1)

Bug Fixes:

- Issues regarding websockets (#58, #59)

## [v0.3.0](https://github.com/fhessel/esp32_https_server/releases/tag/v0.3.0)

New "Features" and other changes:

* Add HTTP Status Code 431 - Header too long
* Added doxgen documentation
* Some Typos
* Allow modification of HTTPSServerConstants using CFLAGS
* Configurable logging
* Use spaces everywhere

Bug Fixes:

* Clean close connections correctly when stopping the server
* Fix off-by-one error in number formatting (e.g. content-length)
* Close WebSockets properly when shutting down the server.
* Handle percent encoding of URL and request parameters.
* WebSocket example: Hostname instead of IP

Breaking Changes:

* (internal) HTTPConnection::clientError/serverError -> raiseError(code, reason)

_For earlier versions, see [releases on GitHub](https://github.com/fhessel/esp32_https_server/releases)._
