add_library(km_common INTERFACE)

set_target_properties(
	km_common PROPERTIES
	PROJECT_LABEL "common"
	FOLDER "km"
	OUTPUT_NAME "km.common"
)

set(PUBLIC_PREFIX "public/km")
target_include_directories(
	km_common
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>"
		"$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

# Determine the target architecture's byte endianess at compile time.
if(CMAKE_CXX_BYTE_ORDER STREQUAL "LITTLE_ENDIAN")
	set(KM_ENDIAN 1)
elseif(CMAKE_CXX_BYTE_ORDER STREQUAL "BIG_ENDIAN")
	set(KM_ENDIAN 2)
endif()
if(KM_ENDIAN)
	target_compile_definitions(
		km_common
		INTERFACE
			"KM_ENDIAN=${KM_ENDIAN}"
	)
endif()

# Public sources.
set(
	PUBLIC_SOURCES
	"base64.h"
	"base64.inl"
	"bit_mask.h"
	"bit_mask.inl"
	"constexpr_utils.h"
	"constexpr_utils.inl"
	"endian.h"
	"endian.inl"
	"event.h"
	"event.inl"
	"format_string.h"
	"format_string.inl"
	"hashed_string.h"
	"hashed_string.inl"
	"hashed_string_utils.h"
	"hashed_string_utils.inl"
	"id.h"
	"id.inl"
	"invoke_greedy.h"
	"invoke_greedy.inl"
	"mac_address.h"
	"mac_address.inl"
	"macro_utils.h"
	"macro_utils.inl"
	"math_utils.h"
	"math_utils.inl"
	"number_utils.h"
	"number_utils.inl"
	"platform.h"
	"scope.h"
	"scope.inl"
	"scoped_value.h"
	"scoped_value.inl"
	"signal.h"
	"signal.inl"
	"span.h"
	"span.inl"
	"span_utils.h"
	"span_utils.inl"
	"string_view.h"
	"string_view.inl"
	"string_view_utils.h"
	"string_view_utils.inl"
	"time.h"
	"time.inl"
	"traits.h"
	"tri_state.h"
	"tri_state.inl"
	"unicode.h"
	"unicode.inl"
	"uuid.h"
	"uuid.inl"
	# Command line parsing utilities.
	"command_line/option.h"
	"command_line/option.inl"
	"command_line/parser.h"
	"command_line/parser.inl"
	"command_line/positional_argument.h"
	"command_line/positional_argument.inl"
	# Hash classes and functions.
	"hashing/fnv1a.h"
	"hashing/fnv1a.inl"
	"hashing/functions.h"
	"hashing/functions.inl"
	"hashing/sha1.h"
	"hashing/sha1.inl"
	"hashing/traits.h"
	# Platform detection headers.
	"platform/architecture.h"
	"platform/compiler.h"
	"platform/features.h"
	"platform/target.h"
	# POSIX extensions (in a portable way).
	"posix/gnu_source.h"
	# Unicode implementations.
	"unicode/ascii.inl"
	"unicode/ucs2.inl"
	"unicode/utf8.inl"
	"unicode/utf16.inl"
	"unicode/utf32.inl"
)
list(TRANSFORM PUBLIC_SOURCES PREPEND "${PUBLIC_PREFIX}/")

# Other sources.
set(
	OTHER_SOURCES
	"km.common.natvis"
	".editorconfig"
)

target_sources(
	km_common
	PUBLIC FILE_SET HEADERS
		BASE_DIRS "public"
		FILES ${PUBLIC_SOURCES}
	PRIVATE
		${OTHER_SOURCES}
)

# Create IDE filters for source files, based on their path.
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PUBLIC_PREFIX}"
	PREFIX "Public sources"
	FILES ${PUBLIC_SOURCES}
)

add_dependencies(
	km_common
	km_cmake
)

km_install_target(
	km_common
	EXPORT_NAME km::common
)
