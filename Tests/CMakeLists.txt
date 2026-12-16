find_package(PerlLibs)

function(add_run_clang_tidy_test check_name)
  add_test(NAME "RunClangTidy.${check_name}" COMMAND ${CMAKE_COMMAND}
    "-DCLANG_TIDY_COMMAND=$<TARGET_FILE:clang-tidy>"
    "-DCLANG_TIDY_MODULE=$<TARGET_FILE:perl-check>"
    "-DCHECK_NAME=${check_name}"
    "-DCLANG_TIDY_CONFIG={\"CheckOptions\":{\"PerlBin\":\"${PERL_EXECUTABLE}\"}}"
    "-DCLANG_TIDY_OPTIONS=-I${PERL_INCLUDE_DIRS} ${PERL_EXTRA_C_FLAGS}"
    "-DRunClangTidy_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}"
    "-DPERL_EXECUTABLE=${PERL_EXECUTABLE}"
    "-DPERL_INCLUDE_PATH=${PERL_INCLUDE_PATH}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/RunClangTidy.cmake"
    )
endfunction()

add_run_clang_tidy_test(perl-literal-sv_setpvn)
add_run_clang_tidy_test(perl-literal-sv_setpvn_mg)
add_run_clang_tidy_test(perl-literal-newSVpvn)
add_run_clang_tidy_test(perl-literal-newSVpvn_flags)
add_run_clang_tidy_test(perl-literal-hv_fetch)
add_run_clang_tidy_test(perl-literal-sv_catpvn)
add_run_clang_tidy_test(perl-literal-sv_catpvn_flags)
add_run_clang_tidy_test(perl-literal-sv_catpvn_nomg)
add_run_clang_tidy_test(perl-literal-savepvn)
add_run_clang_tidy_test(perl-literal-get_cvn_flags)

add_run_clang_tidy_test(perl-undef-sv_setsv)
add_run_clang_tidy_test(perl-undef-sv_setpv)
add_run_clang_tidy_test(perl-undef-sv_setpvn)

add_run_clang_tidy_test(perl-mortal-newSVpvn)
add_run_clang_tidy_test(perl-mortal-newSVsv)

add_run_clang_tidy_test(perl-clear-setpvs)

add_run_clang_tidy_test(perl-unsafe-newsvpv)

if(LLVM_VERSION_MAJOR GREATER_EQUAL 22)
  add_run_clang_tidy_test(perl-unsafe-freesv)
endif()

add_run_clang_tidy_test(perl-macro-callfunc-newx)
add_run_clang_tidy_test(perl-macro-callfunc-newxz)
add_run_clang_tidy_test(perl-macro-callfunc-move)
add_run_clang_tidy_test(perl-macro-callfunc-moved)
add_run_clang_tidy_test(perl-macro-callfunc-copy)
add_run_clang_tidy_test(perl-macro-callfunc-copyd)
add_run_clang_tidy_test(perl-macro-callfunc-zero)
add_run_clang_tidy_test(perl-macro-callfunc-zerod)
