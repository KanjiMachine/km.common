//!
//! \file   km/bit_mask.h
//! \author KanjiMachine
//! \brief  Bit mask template class.
//!

#pragma once

#include "hashing/fnv1a.h"
#include "hashing/functions.h"
#include "platform.h"

// C++
#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>

//! \brief Define a bit mask type based on an existing enum type.
//! \details This macro defines inline operators that automatically convert the enum type to the bit
//! mask type when bit-wise operations are performed.
//! Use this macro inside the namespace where the enum type is defined.
//! Example:
//! \code{.cpp}
//!   enum class my_enum { ... };
//!   KM_DEFINE_BIT_MASK_TYPE(my_bit_mask, (my_enum))
//! \endcode
//! \param T_BIT_MASK_TYPE The name of the bit mask type to declare.
//! \param T_ENUM_TYPE The name of the enum type that the bit mask type is based on; it must be
//! wrapped in an additional pair of parenthesis.
//! \note For enums defined inside classes use KM_DEFINE_CLASS_BIT_MASK_TYPE().
#define KM_DEFINE_BIT_MASK_TYPE(T_BIT_MASK_TYPE, T_ENUM_TYPE) \
	KM_DEFINE_BIT_MASK_TYPE_(T_BIT_MASK_TYPE, T_ENUM_TYPE, )

//! \brief Same as KM_DEFINE_BIT_MASK_TYPE(), but for enums defined in a class scope.
//! \details Use this macro inside the class that contains the definition of the enum type.
//! Example:
//! \code{.cpp}
//!   class m_class {
//!     enum class my_enum { ... };
//!     KM_DEFINE_CLASS_BIT_MASK_TYPE(my_bit_mask, (my_enum))
//!   };
//! \endcode
//! \param T_BIT_MASK_TYPE The name of the bit mask type to declare.
//! \param T_ENUM_TYPE The name of the enum type that the bit mask type is based on; it must be
//! wrapped in an additional pair of parenthesis.
#define KM_DEFINE_CLASS_BIT_MASK_TYPE(T_BIT_MASK_TYPE, T_ENUM_TYPE) \
	KM_DEFINE_BIT_MASK_TYPE_(T_BIT_MASK_TYPE, T_ENUM_TYPE, friend)

namespace km
{

//! \brief Bit mask type.
//! \tparam Enum The enum type that the bit mask type is based on.
template<typename Enum>
class bit_mask
{
	static_assert(std::is_enum_v<Enum>, "km::bit_mask requires an enum type as template parameter.");

public:
	using value_type = std::underlying_type_t<Enum>;
	using enum_type = Enum;

public:
	//! \brief Construct a zero bit mask object.
	constexpr bit_mask() noexcept;
	constexpr bit_mask(bit_mask const&) noexcept = default;
	constexpr bit_mask(bit_mask&&) noexcept;

	//! \brief Construct a bit mask object holding an initial value.
	//! \param t_value The initial value.
	constexpr bit_mask(enum_type t_value) noexcept;

	//! \brief Construct a bit mask object holding an initial value.
	//! \param t_value The initial value.
	explicit constexpr bit_mask(value_type t_value) noexcept;

	//! \brief Check if this bit mask value contains the given flags.
	//! \details This is the same as has_all(), but it expects an argument of type enum_type instead
	//! of bit_mask, and usually with only one bit set.
	//! \param t_value The flags to check.
	//! \return true if all the given flags are set; false otherwise.
	constexpr bool has(enum_type t_value) const noexcept;

	//! \brief Check if this bit mask value contains at least one of the given flags.
	//! \param t_value The flags to check.
	//! \return true if at least one of the given flags are set; false otherwise.
	constexpr bool has_any(bit_mask t_value) const noexcept;

	//! \brief Check if this bit mask value contains all the given flags.
	//! \param t_value The flags to check.
	//! \return true if all the given flags are set; false otherwise.
	constexpr bool has_all(bit_mask t_value) const noexcept;

	//! \brief Add flags to this bit mask.
	//! \details This method is equivalent to '*this |= t_value'.
	//! \param t_value The flags to add.
	//! \return *this.
	constexpr bit_mask& add(bit_mask t_value) noexcept;

	//! \brief Remove flags from this bit mask.
	//! \details This method is equivalent to '*this &= ~t_value'.
	//! \param t_value The flags to remove.
	//! \return *this.
	constexpr bit_mask& remove(bit_mask t_value) noexcept;

	//! \brief Flip flags on this bit mask.
	//! \details This method is equivalent to '*this ^= t_value'.
	//! \param t_value The flags to flip.
	//! \return *this.
	constexpr bit_mask& flip(bit_mask t_value) noexcept;

	//! \brief Add or remove flags from this bit mask.
	//! \param t_value The flags to add or remove.
	//! \param t_enabled Whether the flags should be added (true) or removed (false).
	//! \return *this.
	constexpr bit_mask& toggle(bit_mask t_value, bool t_enabled) noexcept;

	//! \brief Create a copy of this bit mask with some flags added.
	//! \details This method is equivalent to '*this | t_value'.
	//! \param t_value The flags to add.
	//! \return A copy of this bit mask with flags in t_value added.
	constexpr bit_mask with(bit_mask t_value) const noexcept;

	//! \brief Create a copy of this bit mask with some flags added or removed.
	//! \param t_value The flags to add or remove.
	//! \param t_enabled Whether the flags should be added (true) or removed (false).
	//! \return A copy of this bit mask with flags in t_value added or removed according on t_enabled.
	constexpr bit_mask with(bit_mask t_value, bool t_enabled) const noexcept;

	//! \brief Create a copy of this bit mask with some flags removed.
	//! \details This method is equivalent to '*this & ~t_value'.
	//! \param t_value The flags to remove.
	//! \return A copy of this bit mask with flags in t_value removed.
	constexpr bit_mask without(bit_mask t_value) const noexcept;

	//! \brief Create a copy of this bit mask with some flags flipped.
	//! \details This method is equivalent to '*this ^ t_value'.
	//! \param t_value The flags to flip.
	//! \return A copy of this bit mask with flags in t_value flipped.
	constexpr bit_mask with_flipped(bit_mask t_value) const noexcept;

	//! \brief Swap this bit mask object with another one.
	//! \param t_other The bit mask object to swap with.
	void swap(bit_mask& t_other) noexcept;

	//! \brief Compute the hash for this bit mask object.
	//! \note This function is constexpr iff processing value_type with Hash is constexpr.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::is_hash_v<Hash>>* = nullptr>
	constexpr void hash(Hash& t_hash) const noexcept;

	constexpr bit_mask& operator=(bit_mask t_other) noexcept;
	constexpr bool operator==(bit_mask t_other) const noexcept;
	constexpr bool operator!=(bit_mask t_other) const noexcept;
	constexpr bit_mask operator~() const noexcept;
	constexpr bit_mask operator&(bit_mask t_other) const noexcept;
	constexpr bit_mask operator|(bit_mask t_other) const noexcept;
	constexpr bit_mask operator^(bit_mask t_other) const noexcept;

	//! \brief Construct a bit mask that is either this or a zero bit mask value, depending on the enable parameter.
	//! \param t_enable Whether to return this or a zero bit mask.
	//! \return *this if t_enable == true; a zero bit mask value otherwise.
	constexpr bit_mask operator*(bool t_enable) const noexcept;

	constexpr bit_mask& operator&=(bit_mask t_other) noexcept;
	constexpr bit_mask& operator|=(bit_mask t_other) noexcept;
	constexpr bit_mask& operator^=(bit_mask t_other) noexcept;

	//! \brief Keep this bit mask or zero it, depending on the valu eof a boolean flag.
	//! \param t_enable The boolean flag; if true, then the bit mask value is preserved; if false, then the bit mask becomes zero.
	//! \return *this.
	constexpr bit_mask& operator*=(bool t_enable) noexcept;

	explicit constexpr operator value_type() const noexcept { return m_value; }
	explicit constexpr operator enum_type() const noexcept { return enum_type{ m_value }; }
	constexpr operator bool() const noexcept { return m_value != 0; }

private:
	value_type m_value;
};

//! \brief Construct a bit mask that is either the argument bit mask or a zero bit mask value, depending on the enable parameter.
//! \param t_enable Whether to return the bit mask argument or a zero bit mask.
//! \param t_value The bit mask argument.
//! \return t_value if t_enable == true; a zero bit mask value otherwise.
template<typename Enum>
constexpr bit_mask<Enum> operator*(bool t_enable, bit_mask<Enum> t_value) noexcept;

//! \brief Swap two bit mask objects of the same type.
//! \param t_left The first bit mask object.
//! \param t_right The second bit mask object.
template<typename Enum>
void swap(bit_mask<Enum>& t_left, bit_mask<Enum>& t_right) noexcept;

//! \brief Construct a signed integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(int) * CHAR_BIT)
//! \return An integer with only the bit at position t_position set.
constexpr signed int bit(int t_position) noexcept;

//! \brief Construct an unsigned integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(int) * CHAR_BIT)
//! \return An integer with only the bit at position t_position set.
constexpr unsigned int bit_u(int t_position) noexcept;

//! \brief Construct a size value with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(std::size_t) * CHAR_BIT)
//! \return A size value with only the bit at position t_position set.
constexpr std::size_t bit_sz(int t_position) noexcept;

#if KM_HAS_UINT8
//! \brief Construct an 8-bit integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(std::uint8_t) * CHAR_BIT)
//! \return An 8-bit integer with only the bit at position t_position set.
constexpr std::uint8_t bit_8(int t_position) noexcept;
#endif

#if KM_HAS_UINT16
//! \brief Construct a 16-bit integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(std::uint16_t) * CHAR_BIT)
//! \return A 16-bit integer with only the bit at position t_position set.
constexpr std::uint16_t bit_16(int t_position) noexcept;
#endif

#if KM_HAS_UINT32
//! \brief Construct a 32-bit integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(std::uint32_t) * CHAR_BIT)
//! \return A 32-bit integer with only the bit at position t_position set.
constexpr std::uint32_t bit_32(int t_position) noexcept;
#endif

#if KM_HAS_UINT64
//! \brief Construct a 64-bit integer with only a specific bit set.
//! \param t_position The position of the bit to set, in range [0, sizeof(std::uint64_t) * CHAR_BIT)
//! \return A 64-bit integer with only the bit at position t_position set.
constexpr std::uint64_t bit_64(int t_position) noexcept;
#endif

}

// The specialization of std::hash for km::bit_mask is based on FNV-1a.
template<typename Enum>
struct std::hash<km::bit_mask<Enum>> : km::hasher<km::bit_mask<Enum>, km::hashing::fnv1a<std::size_t>> {};

#include "bit_mask.inl"
