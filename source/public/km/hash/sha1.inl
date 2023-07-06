//!
//! @file   km/hash/sha1.inl
//! @author KanjiMachine
//! @brief  Secure Hashing Algorithm, version 1.
//!

#pragma once

#include "sha1.h"

#include "../constexpr_utils.h"
#include "../endian.h"
#include "../math_utils.h"

namespace km::hash
{
constexpr Sha1::Sha1() noexcept :
  m_length{},
  m_h{
    UINT32_C(0x67452301),
    UINT32_C(0xEFCDAB89),
    UINT32_C(0x98BADCFE),
    UINT32_C(0x10325476),
    UINT32_C(0xC3D2E1F0)
  },
  m_block{}
{
}

inline void Sha1::Process(Span<std::byte const> t_bytes) noexcept
{
  std::size_t const size = t_bytes.GetSize();
  std::size_t bytesLeft = size;
  std::size_t currentBlockOffset = static_cast<std::size_t>(m_length) & (sizeof(m_block) - 1);
  while (bytesLeft > 0)
  {
    std::uint64_t const bytesToCopy = std::min(sizeof(m_block) - currentBlockOffset, bytesLeft);
    ::memcpy(m_block + currentBlockOffset, t_bytes.GetData() + size - bytesLeft, bytesToCopy);
    bytesLeft -= bytesToCopy;
    currentBlockOffset += bytesToCopy;
    m_length += bytesToCopy;
    if (currentBlockOffset == sizeof(m_block))
    {
      ProcessCurrentBlock();
      currentBlockOffset = 0;
    }
  }
}

template<typename U, typename>
void Sha1::Process(ObjectTag, U const& t_object) noexcept
{
  return Process({ reinterpret_cast<std::byte const*>(&t_object), sizeof(U) });
}

inline void Sha1::ProcessCurrentBlock() noexcept
{
  std::size_t i;
  std::uint32_t w[80];
  std::uint32_t a = m_h[0];
  std::uint32_t b = m_h[1];
  std::uint32_t c = m_h[2];
  std::uint32_t d = m_h[3];
  std::uint32_t e = m_h[4];

  // Expand the current block to 80 32-bit integers.
  // The first 16 integers are obtained by reinterpreting the block as an array of big-endian integers.
  for (i = 0; i < 16; ++i)
  {
    byteArrayToNumber(m_block + (4 * i), w[i], Endian::Big);
  }
  for (; i < 80; ++i)
  {
    w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
  }

  // Perform 80 cycles.
  for (i = 0; i < 80; ++i)
  {
    std::uint32_t f, k;
    if (i < 20)
    {
      f = (b & c) | ((~b) & d);
      k = UINT32_C(0x5A827999);
    }
    else if (i < 40)
    {
      f = b ^ c ^ d;
      k = UINT32_C(0x6ED9EBA1);
    }
    else if (i < 60)
    {
      f = (b & c) | (b & d) | (c & d);
      k = UINT32_C(0x8F1BBCDC);
    }
    else
    {
      f = b ^ c ^ d;
      k = UINT32_C(0xCA62C1D6);
    }

    std::uint32_t const temp = rotl(a, 5) + f + e + k + w[i];
    e = d;
    d = c;
    c = rotl(b, 30);
    b = a;
    a = temp;
  }

  m_h[0] += a;
  m_h[1] += b;
  m_h[2] += c;
  m_h[3] += d;
  m_h[4] += e;
}

inline Sha1::Result Sha1::Finalize() noexcept
{
  // Push a single 1 bit, then fill the current block with 0 bits until there's 64 bits left in the block.
  std::size_t currentBlockOffset = static_cast<std::size_t>(m_length) & (sizeof(m_block) - 1);
  m_block[currentBlockOffset++] = std::byte(0x80);

  constexpr std::size_t kThreshold = (sizeof(m_block) - sizeof(std::uint64_t));
  if (currentBlockOffset > kThreshold)
  {
    // We need one more block.
    std::uint64_t const bytesToZero = sizeof(m_block) - currentBlockOffset;
    ::memset(m_block + currentBlockOffset, 0, bytesToZero);
    ProcessCurrentBlock();
    currentBlockOffset = 0;
  }

  if (currentBlockOffset < kThreshold)
  {
    std::uint64_t const bytesToZero = kThreshold - currentBlockOffset;
    ::memset(m_block + currentBlockOffset, 0, bytesToZero);
  }

  // Put the total length (in bits) at the end of the last block.
  numberToByteArray(m_length * CHAR_BIT, m_block + kThreshold, Endian::Big);

  // Process the last block.
  ProcessCurrentBlock();

  // Output the result.
  Result result;
  std::size_t offset = 0;
  for (std::size_t i = 0; i < arraySize(m_h); ++i)
  {
    numberToByteArray(m_h[i], reinterpret_cast<std::byte*>(result.data) + offset, Endian::Big);
    offset += sizeof(std::uint32_t);
  }
  return result;
}

inline Sha1::Result sha1(Span<std::byte const> t_bytes) noexcept
{
  Sha1 hasher{};
  hasher.Process(t_bytes);
  return hasher.Finalize();
}

template<typename U, typename>
Sha1::Result sha1(ObjectTag, U const& t_object) noexcept
{
  Sha1 hasher;
  hasher.Process(kObject, t_object);
  return hasher.Finalize();
}
}
