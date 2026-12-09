# Biased word mixer

Status: **raw byte-exact**, 72/72 bytes. The name is descriptive; no historical ownership is claimed.

`MixBiasedWords` iterates over two signed word arrays, adds corresponding samples in the biased signed domain, clamps the biased sum to `0..0xffff`, converts it back by subtracting `0x8000`, and stores the result into the destination array. Its entry VA is embedded at `.rdata` RVA `0x00194570`.

The reconstruction is [`biased_word_mixer.c`](../src/reconstructed/biased_word_mixer.c), ordinary C++ with no assembly. Moving the source-pointer increment immediately after the addition prevents MSVC from combining the sum and bias into a `lea`; storing before the destination increment reproduces the reference's exact subtraction/increment schedule. The strict unmasked comparison in [the report](biased-word-mixer-byteexact-report.json) has zero unmatched bytes. Historical names, array ownership, translation-unit membership, and final link order remain unverified.
