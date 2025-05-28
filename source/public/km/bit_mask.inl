//!
//! \file   km/bit_mask.inl
//! \author KanjiMachine
//! \brief  Bit mask template class.
//!

#pragma once

#include "bit_mask.h"

#include "constexpr_utils.h"
#include "macro_utils.h"

// C++
#include <utility>

#define KM_DEFINE_BIT_MASK_TYPE_(T_BIT_MASK_TYPE, T_ENUM_TYPE, T_FRIEND_DECL) \
	using T_BIT_MASK_TYPE = ::km::bit_mask<KM_UNPACK T_ENUM_TYPE>; \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator&(KM_UNPACK T_ENUM_TYPE t_left, KM_UNPACK T_ENUM_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } & T_BIT_MASK_TYPE{ t_right }; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator&(KM_UNPACK T_ENUM_TYPE t_left, T_BIT_MASK_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } & t_right; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator|(KM_UNPACK T_ENUM_TYPE t_left, KM_UNPACK T_ENUM_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } | T_BIT_MASK_TYPE{ t_right }; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator|(KM_UNPACK T_ENUM_TYPE t_left, T_BIT_MASK_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } | t_right; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator^(KM_UNPACK T_ENUM_TYPE t_left, KM_UNPACK T_ENUM_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } ^ T_BIT_MASK_TYPE{ t_right }; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator^(KM_UNPACK T_ENUM_TYPE t_left, T_BIT_MASK_TYPE t_right) noexcept { return T_BIT_MASK_TYPE{ t_left } ^ t_right; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator*(KM_UNPACK T_ENUM_TYPE t_value, bool t_enable) noexcept { return t_enable ? T_BIT_MASK_TYPE{ t_value } : T_BIT_MASK_TYPE{}; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator*(bool t_enable, KM_UNPACK T_ENUM_TYPE t_value) noexcept { return T_BIT_MASK_TYPE{ t_value } * t_enable; } \
	T_FRIEND_DECL constexpr T_BIT_MASK_TYPE operator~(KM_UNPACK T_ENUM_TYPE t_value) noexcept { return ~T_BIT_MASK_TYPE{ t_value }; }

namespace km
{

template<typename Enum>
constexpr bit_mask<Enum>::bit_mask() noexcept :
	bit_mask{ value_type{} }
{
}

template<typename Enum>
constexpr bit_mask<Enum>::bit_mask(bit_mask&& t_other) noexcept :
	m_value{ km::exchange(t_other.m_value, value_type{}) }
{
}

template<typename Enum>
constexpr bit_mask<Enum>::bit_mask(enum_type t_value) noexcept :
	bit_mask{ static_cast<value_type>(t_value) }
{
}

template<typename Enum>
constexpr bit_mask<Enum>::bit_mask(value_type t_value) noexcept :
	m_value{ t_value }
{
}

template<typename Enum>
constexpr bool bit_mask<Enum>::has(enum_type t_value) const noexcept
{
	return static_cast<value_type>(static_cast<value_type>(t_value) & m_value) == static_cast<value_type>(t_value);
}

template<typename Enum>
constexpr bool bit_mask<Enum>::has_any(bit_mask t_value) const noexcept
{
	return (static_cast<value_type>(t_value) & m_value) != 0;
}

template<typename Enum>
constexpr bool bit_mask<Enum>::has_all(bit_mask t_value) const noexcept
{
	return (value_type{ t_value } & m_value) == value_type{ t_value };
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::add(bit_mask t_value) noexcept
{
	m_value |= t_value.m_value;
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::remove(bit_mask t_value) noexcept
{
	m_value &= static_cast<value_type>(~t_value.m_value);
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::flip(bit_mask t_value) noexcept
{
	m_value ^= t_value.m_value;
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::toggle(bit_mask t_value, bool t_enabled) noexcept
{
	m_value &= static_cast<value_type>(~t_value.m_value);
	m_value |= static_cast<value_type>(t_value.m_value) * static_cast<value_type>(t_enabled);
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::with(bit_mask t_value) const noexcept
{
	return *this | t_value;
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::with(bit_mask t_value, bool t_enabled) const noexcept
{
	return (*this & ~t_value) | (t_value * t_enabled);
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::without(bit_mask t_value) const noexcept
{
	return *this & ~t_value;
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::with_flipped(bit_mask t_value) const noexcept
{
	return *this ^ t_value;
}

template<typename Enum>
void bit_mask<Enum>::swap(bit_mask& t_value) noexcept
{
	using std::swap;
	swap(m_value, t_value.m_value);
}

template<typename Enum>
template<typename Hash, std::enable_if_t<hashing::is_hash_v<Hash>>*>
constexpr void bit_mask<Enum>::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_value);
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::operator=(bit_mask t_other) noexcept
{
	m_value = t_other.m_value;
	return *this;
}

template<typename Enum>
constexpr bool bit_mask<Enum>::operator==(bit_mask t_other) const noexcept
{
	return (m_value == t_other.m_value);
}

template<typename Enum>
constexpr bool bit_mask<Enum>::operator!=(bit_mask t_other) const noexcept
{
	return !operator==(t_other);
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::operator~() const noexcept
{
	return bit_mask{ static_cast<value_type>(~m_value) };
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::operator&(bit_mask t_other) const noexcept
{
	return bit_mask{ static_cast<value_type>(m_value & t_other.m_value) };
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::operator|(bit_mask t_other) const noexcept
{
	return bit_mask{ static_cast<value_type>(m_value | t_other.m_value) };
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::operator^(bit_mask t_other) const noexcept
{
	return bit_mask{ static_cast<value_type>(m_value ^ t_other.m_value) };
}

template<typename Enum>
constexpr bit_mask<Enum> bit_mask<Enum>::operator*(bool t_enable) const noexcept
{
	return bit_mask{ static_cast<value_type>(m_value * static_cast<value_type>(t_enable)) };
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::operator&=(bit_mask t_other) noexcept
{
	m_value &= t_other.m_value;
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::operator|=(bit_mask t_other) noexcept
{
	m_value |= t_other.m_value;
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::operator^=(bit_mask t_other) noexcept
{
	m_value ^= t_other.m_value;
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum>& bit_mask<Enum>::operator*=(bool t_enable) noexcept
{
	m_value *= static_cast<value_type>(t_enable);
	return *this;
}

template<typename Enum>
constexpr bit_mask<Enum> operator*(bool t_enable, bit_mask<Enum> t_value) noexcept
{
	return t_value * t_enable;
}

template<typename Enum>
void swap(bit_mask<Enum>& t_left, bit_mask<Enum>& t_right) noexcept
{
	t_left.swap(t_right);
}

constexpr signed int bit(int t_position) noexcept
{
	return 1 << t_position;
}

constexpr unsigned int bit_u(int t_position) noexcept
{
	return 1u << t_position;
}

constexpr std::size_t bit_sz(int t_position) noexcept
{
	return std::size_t{ 1 } << t_position;
}

#if KM_HAS_UINT8
constexpr std::uint8_t bit_8(int t_position) noexcept
{
	return UINT8_C(1) << t_position;
}
#endif

#if KM_HAS_UINT16
constexpr std::uint16_t bit_16(int t_position) noexcept
{
	return UINT16_C(1) << t_position;
}
#endif

#if KM_HAS_UINT32
constexpr std::uint32_t bit_32(int t_position) noexcept
{
	return UINT32_C(1) << t_position;
}
#endif

#if KM_HAS_UINT64
constexpr std::uint64_t bit_64(int t_position) noexcept
{
	return UINT64_C(1) << t_position;
}
#endif

}
