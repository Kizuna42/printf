# ft_printf

C の可変長引数を読み取り、標準出力に送ったバイト数を返す 42 の課題です。書式を左から1つずつ解析し、幅・精度・接頭辞を決めてから必要な文字を書き込みます。

## 試す

```sh
make
cat > example.c <<'C'
#include "ft_printf.h"

int main(void)
{
    ft_printf("|%-8.3s|%+06d|%#06x|\n", "Tokyo", 42, 42u);
    ft_printf("[%*.*s] 100%%\n", -6, 2, "hello");
    return 0;
}
C
cc -Wall -Wextra -Werror -Iinclude example.c libftprintf.a -o example
./example
```

```text
|Tok     |+00042|0x002a|
[he    ] 100%
```

## どの部分で何を決めるか

| 処理 | 役割 |
| --- | --- |
| [書式](srcs/ft_printf_flag.c) | フラグ、幅と精度を変換ごとに読み取る。`*` は出現した順に引数を消費する |
| [整数](srcs/ft_print_int.c) | 符号、基数の接頭辞、ゼロ埋め、左右の空白を分けて出力する |
| [文字列](srcs/ft_print_s.c) | 精度があれば、その長さを上限に読む。NUL の文字出力も1バイトに数える |
| [出力](srcs/ft_printf_utils.c) | 部分書き込みに対応し、書き込み失敗時は処理を止めて `-1` を返す |

`c s p d i u x X %` と追加の `o`、フラグ `- 0 + #` と空白、幅・精度に対応します。負の幅は左寄せ、負の精度は指定なしとして扱います。`make bonus` も同じライブラリを使います。

この課題の規約では NULL 文字列は `(null)`、NULL ポインタは `0x0` とします。長さ修飾子、浮動小数点数、ワイド文字には対応していません。

## 検査

```sh
make test
make norm
```

[比較テスト](tests/test_matrix.c)は出力そのものと戻り値を調べます。幅を −12 から 12、精度を −2 から 11 まで変え、整数の境界や空文字を含めて比較します。実装に依存する表記は固定した期待値を用います。同梱の libft は、[関数の結果と読み取り範囲](tests/test_libft.c)、[メモリ確保に失敗したときの `ft_split`](tests/alloc/test_split_alloc.c)も調べます。CI では GCC と Clang のビルド、AddressSanitizer と UndefinedBehaviorSanitizer、Norminette を実行します。
