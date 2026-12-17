#include "PerlConfig.h"

#include <llvm/ADT/StringRef.h>
#include <optional>
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/FileUtilities.h"
#include "llvm/Support/Program.h"
#include <filesystem>

using namespace llvm;
namespace sfs = std::filesystem;

// search up the tree to see if we're in a perl source tree
[[nodiscard]] static std::optional<sfs::path>
find_perl_source() {
  auto work = sfs::current_path();

  while (work.has_relative_path()) {
    if (sfs::exists(work / "perl.c") && sfs::exists(work / "perl")) {
      return work;
    }
    work = work.parent_path();
  }

  return {};
}

template <typename T>
raw_ostream &
operator <<(raw_ostream &out, const ArrayRef<T> &arr) {
  int first = true;
  for (auto &item : arr) {
    if (!first)
      out << ' ';
    out << item;
    first = false;
  }
  return out;
}

[[nodiscard]] static int ExecuteAndCapture
(StringRef Executable, ArrayRef<StringRef> Args,
 std::unique_ptr<MemoryBuffer>& Output) {
  SmallString<64> OutputFile;
  if (llvm::sys::fs::createTemporaryFile("perl", "txt", OutputFile)) {
          return -1;
  }
  FileRemover OutputRemover(OutputFile.c_str());
  std::optional<StringRef> inout[] = {
    {""},
    {OutputFile.str()},
    std::nullopt
  };
  int result = llvm::sys::ExecuteAndWait(Executable, Args, std::nullopt,
                                         inout);
  if (result == 0) {
    ErrorOr<std::unique_ptr<MemoryBuffer>> OutputBuf =
      MemoryBuffer::getFile(OutputFile.c_str());
    if (OutputBuf) {
      Output = std::move(*OutputBuf);
    }
  }
  return result;
}

PerlConfig::PerlConfig(clang::tidy::ClangTidyCheck::OptionsView &Options) {
  // <bool> isn't exported and it's definition isn't visible
  auto mult = Options.getLocalOrGlobal<int>("PerlCheckMultiplicity");
  if (mult) {
    UseMultiplicity = *mult;
    errs() << "perl-check: usemultiplicity="
           << (UseMultiplicity ? "define" : "undef")
           << " from configuration\n";
  }
  else {
    UseMultiplicity = false;
    auto perl = Options.getLocalOrGlobal("PerlBin");
    std::string work_perl, work;
    StringRef args[3];
    size_t count = 1;
    if (!perl) {
      auto source_perl = find_perl_source();
      if (source_perl) {
        work_perl = ( *source_perl / "perl" ).string();
        perl = { work_perl };
        work = "-I" + (*source_perl / "lib").string();
        args[1] = work;
        ++count;
      }
      else {
        auto found = llvm::sys::findProgramByName("perl");
        if (found) {
          work_perl = *found;
          perl = { static_cast<llvm::StringRef>(work) };
        }
      }
    }
    if (perl) {
      args[0] = *perl;
      args[count++] = {"-V::usemultiplicity:"};
      ArrayRef<StringRef> argsArr{args, count};
      std::unique_ptr<MemoryBuffer> Output;
      if (ExecuteAndCapture(*perl, argsArr, Output) == 0 &&
          Output) {
        // should be "'define' " or "'undef' "
        UseMultiplicity = Output->getBuffer()[1] == 'd';
        errs() << "perl-check: usemultiplicity="
               << (UseMultiplicity ? "define" : "undef")
               << " from \""
               << argsArr
               << "\"\n";
      }
      else {
        errs() << "perl-check: failed to execute \""
               << argsArr
               << "\", assuming usemultiplicity=undef\n";
      }
    }
    else {
      errs() << "perl-check: no perl found, assuming usemultiplicity=undef\n";
    }
  }
}
