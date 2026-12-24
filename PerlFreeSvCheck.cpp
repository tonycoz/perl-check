#include "PerlCheck.h"
#include "PerlFreeSvCheck.h"
#include "llvm/Support/FormatVariadic.h"
#include <cassert>

using namespace clang;
using namespace clang::tidy;
using namespace clang::ast_matchers;
using namespace perl_check;

PerlFreeSvCheck::PerlFreeSvCheck(
    StringRef Name, ClangTidyContext* Context
    ) :
    ClangTidyCheck(Name, Context)
{
}  

void PerlFreeSvCheck::registerMatchers(MatchFinder* Finder)
{
    Finder->addMatcher(
      callExpr(
        anyOf(
          isExpandedFromMacro("Safefree"),
          callee(functionDecl(hasName("free")).bind("free"))
         ),
         hasArgument(
          0,
          ignoringParenCasts(
            expr(hasType(
              pointerType(pointee(
                typedefType(hasDeclaration(
                  typedefNameDecl(hasAnyName("SV", "AV", "HV", "CV", "IO", "GV"))
                ))
              ))
            ))
        )
      )
    ).bind("call"), this);
}

void PerlFreeSvCheck::check(const MatchFinder::MatchResult& Result)
{
    const auto *matchedCall = Result.Nodes.getNodeAs<CallExpr>("call");
    const auto *freeNode = Result.Nodes.getNodeAs<FunctionDecl>("free");

    llvm::StringRef name = freeNode ? "free" : "Safefree";

    diag(matchedCall->getExprLoc(), "%0() of an SV * should use SvREFCNT_dec()") << name;
}

