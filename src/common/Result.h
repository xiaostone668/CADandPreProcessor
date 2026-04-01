#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace cgp {

enum class ErrorCode {
  Ok = 0,
  UserError,
  RecoverableKernelError,
  FatalKernelError,
  NotImplemented,
};

struct Suggestion {
  std::string message;
};

template <typename T>
class Result {
 public:
  static Result Ok(T value) {
    Result r;
    r.ok_ = true;
    r.value_ = std::move(value);
    r.code_ = ErrorCode::Ok;
    return r;
  }

  static Result Fail(ErrorCode code, std::string message, std::string context = {},
                     std::vector<Suggestion> suggestions = {}) {
    Result r;
    r.ok_ = false;
    r.code_ = code;
    r.message_ = std::move(message);
    r.context_ = std::move(context);
    r.suggestions_ = std::move(suggestions);
    return r;
  }

  bool ok() const { return ok_; }
  const T& value() const { return *value_; }
  T& value() { return *value_; }

  ErrorCode code() const { return code_; }
  const std::string& message() const { return message_; }
  const std::string& context() const { return context_; }
  const std::vector<Suggestion>& suggestions() const { return suggestions_; }

 private:
  bool ok_ = false;
  std::optional<T> value_;
  ErrorCode code_ = ErrorCode::Ok;
  std::string message_;
  std::string context_;
  std::vector<Suggestion> suggestions_;
};

template <>
class Result<void> {
 public:
  static Result Ok() {
    Result r;
    r.ok_ = true;
    r.code_ = ErrorCode::Ok;
    return r;
  }

  static Result Fail(ErrorCode code, std::string message, std::string context = {},
                     std::vector<Suggestion> suggestions = {}) {
    Result r;
    r.ok_ = false;
    r.code_ = code;
    r.message_ = std::move(message);
    r.context_ = std::move(context);
    r.suggestions_ = std::move(suggestions);
    return r;
  }

  bool ok() const { return ok_; }
  ErrorCode code() const { return code_; }
  const std::string& message() const { return message_; }
  const std::string& context() const { return context_; }
  const std::vector<Suggestion>& suggestions() const { return suggestions_; }

 private:
  bool ok_ = false;
  ErrorCode code_ = ErrorCode::Ok;
  std::string message_;
  std::string context_;
  std::vector<Suggestion> suggestions_;
};

}  // namespace cgp

