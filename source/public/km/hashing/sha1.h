//!
//! \file   km/hashing/sha1.h
//! \author KanjiMachine
//! \brief  Secure Hashing Algorithm, version 1.
//!

#pragma once

// C++
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "../span.h"

namespace km::hashing
{

//! \brief The result type produced by the finalize() function.
struct sha1_result
{
	//! \brief The result of the SHA-1 algorithm is a 160-bit value.
	std::uint8_t data[20];
};

//! \brief Incremental Hash class that implements the Secure Hashing Algorithm, version 1.
class sha1
{
public:
	//! \brief The digest type of this hash class.
	using digest_type = sha1_result;

public:
	constexpr sha1() noexcept;

	//! \brief Feed a span of bytes to this hasher.
	//! \param t_bytes The span of bytes to process.
	void process(span<std::byte const> t_bytes) noexcept;

	//! \brief Finalize the hash and return its value.
	//! \note The hasher instance should not be re-used.
	//! \return The computed hash value.
	digest_type finalize() noexcept;

private:
	//! \brief Process the current block of data.
	void process_current_block() noexcept;

private:
	//! \brief Length of the data hashed so far.
	std::uint64_t m_length;

	//! \brief The 5 registers that store the incremental hash value between blocks.
	std::uint32_t m_h[5];

	//! \brief Data for the current block.
	std::byte m_block[64];
};

}

#include "sha1.inl"
