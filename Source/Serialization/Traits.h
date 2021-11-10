#pragma once

// C++
#include <type_traits>

namespace km::serialization
{
struct IArchive;
}

namespace km::serialization::traits
{

template<typename T>
struct ForceNonConstRef
{
  template<typename U, class = typename std::enable_if<std::is_same<T, U>::value, T>::type>
  operator const U&() = delete;

  template<typename U, class = typename std::enable_if<std::is_same<T, U>::value, T>::type>
  operator U&();
};

template<typename A, typename B>
using EnableIfSame = typename std::enable_if<std::is_same<A, B>::value, bool>::type;

template<typename T>
constexpr auto checkHasFunctionSerialize(int) ->
  EnableIfSame<decltype(serialize(std::declval<IArchive&>(), std::declval<T&>())), bool>
{
  return true;
}

template<typename>
constexpr bool checkHasFunctionSerialize(...)
{
  return false;
}

template<typename T>
constexpr auto checkHasMemberSerialize(int) ->
  EnableIfSame<decltype(std::declval<T>().Serialize(ForceNonConstRef<IArchive>{})), bool>
{
  return true;
}

template<typename>
constexpr bool checkHasMemberSerialize(...)
{
  return false;
}

template<typename T>
constexpr bool kHasFunctionSerialize = checkHasFunctionSerialize<T>(0);

template<typename T>
constexpr bool kHasMemberSerialize = checkHasMemberSerialize<T>(0);

template<typename T>
constexpr bool kHasSerialize = kHasMemberSerialize<T> || kHasFunctionSerialize<T>;

template<typename T>
constexpr bool kHasUnambiguousSerialize = kHasMemberSerialize<T> ^ kHasFunctionSerialize<T>;

}
// namespace km::serialization::traits
