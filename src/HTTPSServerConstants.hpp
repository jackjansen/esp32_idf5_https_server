#ifndef SRC_HTTPSSERVERCONSTANTS_HPP_
#define SRC_HTTPSSERVERCONSTANTS_HPP_

#include "Arduino.h"

// 1: Error
// 2: Error + Warn
// 3: Error + Warn + Info
// 4: Error + Warn + Info + Debug

#ifndef HTTPS_LOGLEVEL
  #define HTTPS_LOGLEVEL 3
#endif

#ifdef HTTPS_LOGTIMESTAMP
  #define HTTPS_LOGTAG(LVL) Serial.printf("[HTTPS:" LVL ":%10lu] ", millis())
#else
  #define HTTPS_LOGTAG(LVL) Serial.print("[HTTPS:" LVL "] ")
#endif

#if HTTPS_LOGLEVEL > 0
  #define HTTPS_LOGE(...) HTTPS_LOGTAG("E");Serial.printf(__VA_ARGS__);Serial.println()
#else
  #define HTTPS_LOGE(...) do {} while (0)
#endif

#if HTTPS_LOGLEVEL > 1
  #define HTTPS_LOGW(...) HTTPS_LOGTAG("W");Serial.printf(__VA_ARGS__);Serial.println()
#else
  #define HTTPS_LOGW(...) do {} while (0)
#endif

#if HTTPS_LOGLEVEL > 2
  #define HTTPS_LOGI(...) HTTPS_LOGTAG("I");Serial.printf(__VA_ARGS__);Serial.println()
#else
  #define HTTPS_LOGI(...) do {} while (0)
#endif

#if HTTPS_LOGLEVEL > 3
  #define HTTPS_LOGD(...) HTTPS_LOGTAG("D");Serial.printf(__VA_ARGS__);Serial.println()
#else
  #define HTTPS_LOGD(...) do {} while (0)
#endif

// The following lines define limits of the protocol. Exceeding these limits will lead to a 500 error

// Maximum of header lines that are parsed
#ifndef HTTPS_REQUEST_MAX_HEADERS
#define HTTPS_REQUEST_MAX_HEADERS               20
#endif

// Maximum length of the request line (GET /... HTTP/1.1)
#ifndef HTTPS_REQUEST_MAX_REQUEST_LENGTH
#define HTTPS_REQUEST_MAX_REQUEST_LENGTH       128
#endif

// Maximum length of a header line (including name and value)
#ifndef HTTPS_REQUEST_MAX_HEADER_LENGTH
#define HTTPS_REQUEST_MAX_HEADER_LENGTH        384
#endif

// Chunk size used for reading data from the ssl-enabled socket
#ifndef HTTPS_CONNECTION_DATA_CHUNK_SIZE
#define HTTPS_CONNECTION_DATA_CHUNK_SIZE       512
#endif

// Size (in bytes) of the Connection:keep-alive Cache (we need to be able to
// store-and-forward the response to calculate the content-size)
#ifndef HTTPS_KEEPALIVE_CACHESIZE
#define HTTPS_KEEPALIVE_CACHESIZE              1400
#endif

// Timeout for an HTTPS connection without any transmission
#ifndef HTTPS_CONNECTION_TIMEOUT
#define HTTPS_CONNECTION_TIMEOUT               20000
#endif

// If a new client is waiting while all connections are in use, or there is too little memory for
// another TLS connection, the connection that has been idle longest is closed. A connection is
// idle between two requests, or if the client sent nothing for this long (ms) after connecting.
#ifndef HTTPS_UNUSED_CONNECTION_IDLE_TIME
#define HTTPS_UNUSED_CONNECTION_IDLE_TIME      1000
#endif

// Free memory (in bytes) needed for another TLS connection: about 42 KB in use, 15 KB more
// during the handshake
#ifndef HTTPS_MIN_FREE_HEAP
#define HTTPS_MIN_FREE_HEAP                    60000
#endif

// Method of a ResourceNode that handles requests with any method
#define HTTPS_METHOD_ANY                       "*"

// Timeout for a request body: give up if the client sends nothing for this long (ms) while
// the server is waiting for the rest of the body. The server's loop() blocks during that time.
#ifndef HTTPS_BODY_TIMEOUT
#define HTTPS_BODY_TIMEOUT                     5000
#endif

// Timeout used to wait for shutdown of SSL connection (ms)
// (time for the client to return notify close flag) - without it, truncation attacks might be possible
#ifndef HTTPS_SHUTDOWN_TIMEOUT
#define HTTPS_SHUTDOWN_TIMEOUT                 5000
#endif

// Length of a SHA1 hash
#ifndef HTTPS_SHA1_LENGTH
#define HTTPS_SHA1_LENGTH                      20
#endif

#endif /* SRC_HTTPSSERVERCONSTANTS_HPP_ */
