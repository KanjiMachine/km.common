add_library(km_common INTERFACE)

set_target_properties(
	km_common PROPERTIES
	PROJECT_LABEL "Common"
	FOLDER "KM"
	OUTPUT_NAME "KM.Common"
	EXPORT_NAME "Common"
)

set(PUBLIC_PREFIX "Public/KM")
target_include_directories(
	km_common
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Public>"
		"$<INSTALL_INTERFACE:Public>"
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
	"Base64.h"
	"Base64.inl"
	"BitMask.h"
	"BitMask.inl"
	"ConstexprUtils.h"
	"ConstexprUtils.inl"
	"Endian.h"
	"Endian.inl"
	"Event.h"
	"Event.inl"
	"FormatString.h"
	"FormatString.inl"
	"Id.h"
	"Id.inl"
	"MacAddress.h"
	"MacAddress.inl"
	"MacroUtils.h"
	"MacroUtils.inl"
	"MathUtils.h"
	"MathUtils.inl"
	"NumberToString.h"
	"NumberToString.inl"
	"Platform.h"
	"ScopedValue.h"
	"ScopedValue.inl"
	"Span.h"
	"Span.inl"
	"SpanUtils.h"
	"SpanUtils.inl"
	"StringView.h"
	"StringView.inl"
	"StringViewUtils.h"
	"StringViewUtils.inl"
	"Time.h"
	"Time.inl"
	"Traits.h"
	"TriState.h"
	"TriState.inl"
	"Uuid.h"
	"Uuid.inl"
	# Command line parsing utilities.
	"CommandLine/Option.h"
	"CommandLine/Option.inl"
	"CommandLine/Parser.h"
	"CommandLine/Parser.inl"
	# Hash classes and functions.
	"Hash/Common.h"
	"Hash/Fnv1a.h"
	"Hash/Fnv1a.inl"
	"Hash/Sha1.h"
	"Hash/Sha1.inl"
)
list(TRANSFORM PUBLIC_SOURCES PREPEND "${PUBLIC_PREFIX}/")

# Other sources.
set(
	OTHER_SOURCES
	"KM.Common.natvis"
)

target_sources(
	km_common
	PUBLIC FILE_SET HEADERS
		BASE_DIRS "Public"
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

km_install_target(km_common)

add_dependencies(
	km_common
	km_cmake
)
