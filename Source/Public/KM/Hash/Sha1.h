//!
//! @file   KM/Hash/Sha1.h
//! @author KanjiMachine
//! @brief  Secure Hashing Algorithm, version 1.
//!

#pragma once

#include "Common.h"
#include "../Span.h"

// C++
#include <cstddef>
#include <cstdint>
#include <type_traits>

//! @brief Namespace hosting constexpr hashing classes and functions.
namespace km::hash
{
//! @brief Incremental hasher class that implements the Secure Hashing Algorithm, version 1.
class Sha1
{
	struct State;

public:
	//! @brief The result type produced by the Finalize() function.
	struct Result
	{
		//! @brief The result of the SHA-1 algorithm is a 160-bit value.
		std::uint8_t data[20];
	};

public:
	constexpr Sha1() noexcept;

	//! @brief Feed a span of bytes to this hasher.
	//! @param t_bytes The span of bytes to process.
	void Process(Span<std::byte const> t_bytes) noexcept;

	//! @brief Feed a trivially copyable object to this hasher.
	//! @param t_object The object whose object representation will be processed.
	//! @return this.
	template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
	void Process(ObjectTag, U const& t_object) noexcept;

	//! @brief Finalize the hash and return its value.
	//! The hasher instance should not be re-used.
	//! @return The computed hash value.
	Result Finalize() noexcept;

private:
	//! @brief Process the current block of data.
	void ProcessCurrentBlock() noexcept;

private:
	//! @brief Length of the data hashed so far.
	std::uint64_t m_length;
	//! @brief The 5 registers that store the incremental hash value between blocks.
	std::uint32_t m_h[5];
	//! @brief Data for the current block.
	std::byte m_block[64];
};

//! @brief Computes the hash of a span of bytes using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_bytes The span of bytes to process.
//! @return The FNV-1a hash of the given span of bytes.
Sha1::Result sha1(Span<std::byte const> t_bytes) noexcept;

//! @brief Computes the hash of the object representation of a trivially copyable object using the Fowler-Noll-Vo hashing algorithm FNV-1a.
//! @tparam T The hash result type.
//! @param t_object The object whose object representation will be processed.
//! @return The FNV-1a hash of the given object's object representation.
template<typename U, typename = std::enable_if_t<std::is_trivially_copyable_v<U>>>
Sha1::Result sha1(ObjectTag, U const& t_object) noexcept;
}

#include "Sha1.inl"
