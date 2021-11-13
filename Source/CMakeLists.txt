add_library(km_common INTERFACE)

set_target_properties(
	km_common PROPERTIES
	PROJECT_LABEL "Common"
	OUTPUT_NAME "KM.Common"
	EXPORT_NAME "Common"
)

km_target_sources(
	km_common
	# Basic stuff.
	INCLUDE_PREFIX "KM"
		"BitMask.h" PUBLIC_HEADER
		"TypeId.h" PUBLIC_HEADER
	# Serialization framework.
	INCLUDE_PREFIX "KM/Serialization"
		"Serialization/Decorators.h" PUBLIC_HEADER
		"Serialization/IArchive.h" PUBLIC_HEADER
		"Serialization/SectionScope.h" PUBLIC_HEADER
		"Serialization/Size.h" PUBLIC_HEADER
		"Serialization/Stl.h" PUBLIC_HEADER
		"Serialization/Traits.h" PUBLIC_HEADER
)

# We don't have a per-target export file, as KM.Common defines only one target.
km_install_target(km_common NO_EXPORT)
