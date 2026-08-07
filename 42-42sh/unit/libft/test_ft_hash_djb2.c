/* SUBJECT: ft_hash_djb2 */
/* LIBFT_42SH.md §3.7 — only pull this in if t_table's linear scan is ever
 * profiled as an actual bottleneck (E5's PATH cache runs on every external
 * command). Until then this file will sit at PENDING, which is the correct
 * state: the spec says don't build it up front. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(is_deterministic)
{
	ASSERT_INT(ft_hash_djb2("PATH"), ft_hash_djb2("PATH"));
	ASSERT_INT(ft_hash_djb2(""), ft_hash_djb2(""));
}

/* The canonical djb2: h = 5381; h = h * 33 + c. The empty string therefore
 * hashes to the seed. Pinning this makes the function reproducible across
 * machines, which matters if a hashed table ever gets dumped or compared.
 * If you implement the xor variant (h * 33 ^ c) instead, these three
 * constants change — update them here and say which variant you chose. */
TEST(matches_the_canonical_djb2_values)
{
	ASSERT_INT(5381u, ft_hash_djb2(""));
	ASSERT_INT(177670u, ft_hash_djb2("a"));
	ASSERT_INT(193485963u, ft_hash_djb2("abc"));
}

TEST(differs_for_different_inputs)
{
	ASSERT(ft_hash_djb2("PATH") != ft_hash_djb2("HOME"));
	ASSERT(ft_hash_djb2("a") != ft_hash_djb2("b"));
}

/* Anagrams and transpositions are the pathological case for a bad hash, and
 * variable names in a shell differ by very little. */
TEST(is_order_sensitive)
{
	ASSERT(ft_hash_djb2("ab") != ft_hash_djb2("ba"));
	ASSERT(ft_hash_djb2("VAR1") != ft_hash_djb2("VAR2"));
	ASSERT(ft_hash_djb2("LD_LIBRARY_PATH") != ft_hash_djb2("LD_PRELOAD_PATH"));
}

TEST(distinguishes_long_similar_keys)
{
	char		a[64];
	char		b[64];
	uint32_t	ha;
	uint32_t	hb;

	memset(a, 'x', sizeof(a) - 1);
	memset(b, 'x', sizeof(b) - 1);
	a[sizeof(a) - 1] = '\0';
	b[sizeof(b) - 1] = '\0';
	b[40] = 'y';
	ha = ft_hash_djb2(a);
	hb = ft_hash_djb2(b);
	ASSERT(ha != hb);
}

/* 500 realistic keys with no collisions is not a proof of quality, but a
 * collision here means the hash is broken, not unlucky. */
TEST(realistic_key_set_has_no_collisions)
{
	uint32_t	seen[500];
	char		key[24];
	size_t		i;
	size_t		j;

	i = 0;
	while (i < 500)
	{
		snprintf(key, sizeof(key), "SHELL_VAR_%zu", i);
		seen[i] = ft_hash_djb2(key);
		j = 0;
		while (j < i)
		{
			if (seen[j] == seen[i])
				ASSERT_MSG(0, "hash collision on a 500-key sequential set");
			j++;
		}
		i++;
	}
}

int	main(void)
{
	RUN(is_deterministic);
	RUN(matches_the_canonical_djb2_values);
	RUN(differs_for_different_inputs);
	RUN(is_order_sensitive);
	RUN(distinguishes_long_similar_keys);
	RUN(realistic_key_set_has_no_collisions);
	return (ft_test_summary());
}
