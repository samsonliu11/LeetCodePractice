// Time: O(L) to construct for L dictionary letters, O(|word|) per call
// Space: O(L)
// Topic: Design, Hash Table, String

type Encrypter struct {
	code  [26]string
	words map[string]int
}

func Constructor(keys []byte, values []string, dictionary []string) Encrypter {
	e := Encrypter{words: make(map[string]int, len(dictionary))}
	for i, key := range keys {
		e.code[key-'a'] = values[i]
	}
	// A word decrypts to a dictionary entry exactly when it is that entry's encryption.
	for _, word := range dictionary {
		if encrypted := e.Encrypt(word); encrypted != "" {
			e.words[encrypted]++
		}
	}
	return e
}

func (this *Encrypter) Encrypt(word1 string) string {
	result := make([]byte, 0, 2*len(word1))
	for i := range len(word1) {
		pair := this.code[word1[i]-'a']
		if pair == "" {
			return ""
		}
		result = append(result, pair...)
	}
	return string(result)
}

func (this *Encrypter) Decrypt(word2 string) int {
	return this.words[word2]
}
