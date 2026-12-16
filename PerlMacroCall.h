#pragma once

#include <string>
#include "llvm/ADT/StringRef.h"
#include "PerlClangTidyCheck.h"

class PerlMacroCall : public clang::tidy::ClangTidyCheck
{
  std::string FuncName;
  std::string MacroName;
public:
  // Construct a new check
  //  Name, Context - passed to base constructor
  //
  PerlMacroCall(llvm::StringRef Name,
                clang::tidy::ClangTidyContext* Context,
                llvm::StringRef FuncName_,
                llvm::StringRef MacroName_);
  void registerMatchers(clang::ast_matchers::MatchFinder* Finder) override;
  void check(const clang::ast_matchers::MatchFinder::MatchResult& Result) override;
};
