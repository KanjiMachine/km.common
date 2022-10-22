add_library(km_common INTERFACE)

set_target_properties(
	km_common PROPERTIES
	PROJECT_LABEL "Common"
	OUTPUT_NAME "KM.Common"
	EXPORT_NAME "Common"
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

km_target_sources(
	km_common
	"KM.Common.natvis"
	INCLUDE_PREFIX "KM"
	"BitMask.h" PUBLIC_HEADER
	"ConstexprUtils.h" PUBLIC_HEADER
	"ConstexprUtils.inl" PUBLIC_HEADER
	"Date.h" PUBLIC_HEADER
	"Date.inl" PUBLIC_HEADER
	"Endian.h" PUBLIC_HEADER
	"Endian.inl" PUBLIC_HEADER
	"MacAddress.h" PUBLIC_HEADER
	"MacAddress.inl" PUBLIC_HEADER
	"MacroUtils.h" PUBLIC_HEADER
	"MacroUtils.inl" PUBLIC_HEADER
	"Span.h" PUBLIC_HEADER
	"Span.inl" PUBLIC_HEADER
	"SpanUtils.h" PUBLIC_HEADER
	"SpanUtils.inl" PUBLIC_HEADER
	"Time.h" PUBLIC_HEADER
	"Time.inl" PUBLIC_HEADER
	"Traits.h" PUBLIC_HEADER
	"TriState.h" PUBLIC_HEADER
	"TriState.inl" PUBLIC_HEADER
	"TypeId.h" PUBLIC_HEADER
	"Uuid.h" PUBLIC_HEADER
	"Uuid.inl" PUBLIC_HEADER
	INCLUDE_PREFIX "KM/CommandLine"
	"CommandLine/Option.h" PUBLIC_HEADER
	"CommandLine/Option.inl" PUBLIC_HEADER
	"CommandLine/Parser.h" PUBLIC_HEADER
	"CommandLine/Parser.inl" PUBLIC_HEADER
)

# We don't have a per-target export file, as KM.Common defines only one target.
km_install_target(km_common NO_EXPORT)

# This is the only component of this project, so the main export file is be the component export file.
install(
	EXPORT "${PROJECT_NAME}.Common"
	DESTINATION "${KM_CMAKE_INSTALL_PREFIX}"
	NAMESPACE "${KM_EXPORT_NAMESPACE}"
	FILE "${PROJECT_NAME}-config.cmake"
)
