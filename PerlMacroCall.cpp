#include "PerlCheck.h"
#include "PerlMacroCall.h"
#include "clang/AST/Expr.h"
#include "llvm/Support/FormatVariadic.h"
#include <cassert>

using namespace clang;
using namespace clang::tidy;
using namespace clang::ast_matchers;
using namespace perl_check;

PerlMacroCall::PerlMacroCall(
    StringRef Name, ClangTidyContext* Context,
    llvm::StringRef FuncName_, llvm::StringRef MacroName_
    ) :
  ClangTidyCheck(Name, Context),
  FuncName(FuncName_), MacroName(MacroName_)
{
}  

void PerlMacroCall::registerMatchers(MatchFinder* Finder)
{
    Finder->addMatcher(
      callExpr(
               callee(functionDecl(hasName(FuncName))),
               hasAnyArgument(expr(hasDescendant(callExpr().bind("called")))),
               isExpandedFromMacro(MacroName)
        ).bind("call"), this);
}

void PerlMacroCall::check(const MatchFinder::MatchResult& Result)
{
  const auto *matchedCall = Result.Nodes.getNodeAs<CallExpr>("call");
    const auto *insideCall = Result.Nodes.getNodeAs<CallExpr>("called");

    const LangOptions &Opts = getLangOpts();

    std::string calledName = "(unknown)";
    auto fd = insideCall->getDirectCallee();
    if (fd) {
      calledName = fd->getNameAsString();
    }

    diag(matchedCall->getExprLoc(), "Call to %0() likely expanded twice in %1() expansion") << calledName << MacroName;
}

