#include "SmtpEmailChannel.hpp"

#include <curl/curl.h>

#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace {

std::string env(const char* name) {
    const char* value = std::getenv(name);
    return value ? value : "";
}

// libcurl reads the email body through this callback, piece by piece.
struct Upload {
    std::string data;
    std::size_t pos = 0;
};

std::size_t readBody(char* buffer, std::size_t size, std::size_t count, void* userdata) {
    Upload* upload = static_cast<Upload*>(userdata);
    const std::size_t room = size * count;
    const std::size_t left = upload->data.size() - upload->pos;
    const std::size_t n = left < room ? left : room;
    std::memcpy(buffer, upload->data.data() + upload->pos, n);
    upload->pos += n;
    return n;
}

}  // namespace

SmtpSettings SmtpSettings::fromEnvironment() {
    SmtpSettings s;
    if (!env("SMTP_HOST").empty()) s.host = env("SMTP_HOST");
    if (!env("SMTP_PORT").empty()) s.port = std::stoi(env("SMTP_PORT"));
    s.user = env("SMTP_USER");
    s.password = env("SMTP_PASSWORD");
    if (s.user.empty() || s.password.empty()) {
        throw std::runtime_error("set SMTP_USER and SMTP_PASSWORD to send real emails");
    }
    return s;
}

void SmtpEmailChannel::send(const std::string& recipient, const std::string& message) {
    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("could not start libcurl");

    Upload upload;
    upload.data = "From: Order System <" + settings.user + ">\r\n"
                  "To: <" + recipient + ">\r\n"
                  "Subject: Order confirmation\r\n"
                  "Content-Type: text/plain; charset=UTF-8\r\n"
                  "\r\n" +
                  message + "\r\n";

    const std::string url = "smtps://" + settings.host + ":" + std::to_string(settings.port);
    const std::string from = "<" + settings.user + ">";
    curl_slist* recipients = curl_slist_append(nullptr, ("<" + recipient + ">").c_str());

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERNAME, settings.user.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, settings.password.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, readBody);
    curl_easy_setopt(curl, CURLOPT_READDATA, &upload);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    const CURLcode result = curl_easy_perform(curl);
    curl_slist_free_all(recipients);
    curl_easy_cleanup(curl);

    if (result != CURLE_OK) {
        throw std::runtime_error(std::string("email could not be sent: ") + curl_easy_strerror(result));
    }
}
