# ##############################################################################
# Pretty-printed CMake messages
# ##############################################################################
# Colorized, consistently prefixed status output for this project. Colors are
# emitted only when stdout is a terminal (and not disabled), so log files and
# CI stay clean.
#
#   clarion_utils_section("Title")      -> blank line + bold underlined heading
#   clarion_utils_status("msg")         -> [clarion] msg
#   clarion_utils_ok("msg")             -> [clarion] green check + msg
#   clarion_utils_warn("msg")           -> [clarion] yellow warn + msg (STATUS)
#   clarion_utils_item("label" "value") -> aligned "  label : value"

# Decide whether to emit ANSI color. CMake has no isatty for its own stdout
# (execute_process pipes the child, so `test -t 1` always reports "no tty"), so
# we use the TERM env var as the interactive signal. Precedence:
#   1. CLARION_UTILS_COLOR set explicitly        -> honored as-is
#   2. CLICOLOR_FORCE env non-zero                -> on (overrides everything)
#   3. NO_COLOR set, or CLICOLOR=0                -> off (https://no-color.org)
#   4. TERM set and not "dumb" (Windows: a modern terminal) -> on, else off
# Caveat: TERM stays set when redirecting to a file from a terminal, so for that
# case disable with NO_COLOR=1; CI / non-interactive shells have no usable TERM.
if(NOT DEFINED CLARION_UTILS_COLOR)
  if(DEFINED ENV{CLICOLOR_FORCE} AND NOT "$ENV{CLICOLOR_FORCE}" STREQUAL "0")
    set(CLARION_UTILS_COLOR ON)
  elseif(DEFINED ENV{NO_COLOR} OR "$ENV{CLICOLOR}" STREQUAL "0")
    set(CLARION_UTILS_COLOR OFF)
  elseif(WIN32)
    # Old Windows consoles don't grok ANSI; only modern terminals advertise it.
    if(DEFINED ENV{WT_SESSION} OR DEFINED ENV{ConEmuANSI} OR DEFINED ENV{ANSICON})
      set(CLARION_UTILS_COLOR ON)
    else()
      set(CLARION_UTILS_COLOR OFF)
    endif()
  elseif(DEFINED ENV{TERM} AND NOT "$ENV{TERM}" STREQUAL ""
         AND NOT "$ENV{TERM}" STREQUAL "dumb")
    set(CLARION_UTILS_COLOR ON)
  else()
    set(CLARION_UTILS_COLOR OFF)
  endif()
endif()

if(CLARION_UTILS_COLOR)
  string(ASCII 27 clarion_utils_esc)
  set(clarion_utils_reset "${clarion_utils_esc}[0m")
  set(clarion_utils_bold "${clarion_utils_esc}[1m")
  set(clarion_utils_dim "${clarion_utils_esc}[2m")
  set(clarion_utils_under "${clarion_utils_esc}[4m")
  set(clarion_utils_red "${clarion_utils_esc}[31m")
  set(clarion_utils_green "${clarion_utils_esc}[32m")
  set(clarion_utils_yellow "${clarion_utils_esc}[33m")
  set(clarion_utils_blue "${clarion_utils_esc}[34m")
  set(clarion_utils_cyan "${clarion_utils_esc}[36m")
  set(clarion_utils_check "✓")
  set(clarion_utils_warnsym "⚠")
else()
  set(clarion_utils_reset "")
  set(clarion_utils_bold "")
  set(clarion_utils_dim "")
  set(clarion_utils_under "")
  set(clarion_utils_red "")
  set(clarion_utils_green "")
  set(clarion_utils_yellow "")
  set(clarion_utils_blue "")
  set(clarion_utils_cyan "")
  # Plain ASCII when color is off (piped/CI/non-UTF-8 logs).
  set(clarion_utils_check "OK:")
  set(clarion_utils_warnsym "WARN:")
endif()

set(clarion_utils_tag
    "${clarion_utils_dim}${clarion_utils_cyan}[clarion_utils]${clarion_utils_reset}"
)

function(clarion_utils_section title)
  message(STATUS "")
  message(STATUS
          "${clarion_utils_bold}${clarion_utils_under}${title}${clarion_utils_reset}"
  )
endfunction()

function(clarion_utils_status msg)
  message(STATUS "${clarion_utils_tag} ${msg}")
endfunction()

function(clarion_utils_ok msg)
  message(
    STATUS
    "${clarion_utils_tag} ${clarion_utils_green}${clarion_utils_check}${clarion_utils_reset} ${msg}"
  )
endfunction()

function(clarion_utils_warn msg)
  message(
    STATUS
    "${clarion_utils_tag} ${clarion_utils_yellow}${clarion_utils_warnsym} ${msg}${clarion_utils_reset}"
  )
endfunction()

function(clarion_utils_item label value)
  message(STATUS
          "  ${clarion_utils_blue}${label}${clarion_utils_reset} : ${value}")
endfunction()
