
function(set_msvc_runtime target)
  if(MSVC)
    set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

    target_compile_options(${target} PRIVATE
      $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
      $<$<CXX_COMPILER_ID:MSVC>:/W4>
      $<$<CXX_COMPILER_ID:MSVC>:/MP>
      $<$<CXX_COMPILER_ID:MSVC>:/EHsc>
    )

    target_compile_definitions(${target} PRIVATE UNICODE _UNICODE)

    target_compile_definitions(${target} PRIVATE
      $<$<CONFIG:Debug>:DEBUG>
      $<$<CONFIG:Debug>:_DEBUG>
    )

  endif()
endfunction()