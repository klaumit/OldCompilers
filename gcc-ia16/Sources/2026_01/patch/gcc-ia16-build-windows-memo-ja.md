gcc-ia16のWindows版をdebian 13 (trixie) で野良ビルドするための自分用メモ:
2026-01-31 lpproj



現状、いろいろ不十分。  
正直、-mdosx や -melks でちゃんとバイナリ作れるようにするにはどうしたものやら。Windows上でどうにかしたい場合は WSL のUbuntu内でやるのがたぶんいちばん楽だと思います…



## ここからはじめる

https://gitlab.com/tkchia/build-ia16/



## ビルドに必要なツール

* 要するに「gcc(6.3.0)をクロスコンパイルするときに必要なツールやパッケージ」が必要になる。ただ…環境によってすでに入ってたり入ってなかったりするものが違いすぎるので、必須パッケージの完全な特定が難しい。いやほんとマジでわからん…
* gcc/g++関連は build-essential 入れればだいたい入ると思う。
* [本家の .gitlab-ci.yml](https://gitlab.com/tkchia/build-ia16/-/blob/master/.gitlab-ci.yml) 見るとUbuntuで必要なパッケージはだいたいわかる（が、Windows関連はビルド対象ではないので入っていない）
* dosemuはlibi86のテストやcausewayのビルドに使うが、テストしないなら必要ない。自分は入れずに済ませる方向で対処した（ぶっちゃけ入れてもうまくビルドが進むとは限らないので…）。
* dosboxはcausewayのビルド時に使う。
* zip, 7zipなどは追加導入しないとダメかも。
* dos2unixは追加導入が必要だった（causewayのビルドで使う）。
* upxは[UPX公式サイト](https://upx.github.io/)にあるバイナリを手動でインストールして使う。apt-get経由でインストール可能なucl版はバイナリ圧縮率が劣る。（自分はupx-\*-amd64-linux.tar.xzを適当な場所に展開してsudo install upx /usr/local/bin とかそんな感じでやりました…）



## ビルドに必要なツール(mingw32関連)

* apt-get install g++-mingw-w64 mingw-w64-tools
* g++-mingw-w64 でmingw-w64方面のgcc/g++関連はだいたい全部(i686/x86\_64)入ると思う。mingw-w64-tools のほうはmingw用のpkg-configが入ってるので、クロス環境向けのconfigureのことを考えると多分入れた方がいいと思う。



## ビルド手順（ホスト環境）

ホスト環境(amd64 linux)用の gcc-ia16 をビルドするときは、build-ia16の README.md に書いてある順番にビルドする。
ふつうだな…！



### fetch.sh

gcc-ia16やbinutils-ia16、newlib-ia16はそのままgit cloneするとダウンロード量と時間がひどいことになるので、shallowオプションをつけたほうがいいかもしれない。

./fetch.sh gitlabs.com shallow

昔の経験だと、libi86とcausewayはリポジトリの更新が入ると update.sh 実行後のビルドがよく失敗したので、そのつど個別のリポジトリを消去してから手動で git clone --recurse-submodules し直していた。



### causeway

ビルドが難しかった。これが作れないと libi86 がそのままビルドできない。

むかしdebian 9でビルドしていた時は少なくともソース修正の必要はなかった気がするが、13に入っているgccだとバージョンが新しすぎて古いソースのビルドに支障が出るらしい。
CFLAGSに-std=gnu90とか-std=gnu11とかつけて古めの標準にすると一応だいたい通る。

mingw関連のgccが入っていると途中でMS-DOS Playerのビルドを始めたりするので、WINCCとWINCXXを適当につぶしておく。



### libi86

自分の環境だと testsuite（tests）関係でだいたい刺さって固まるので、テストしないように微妙に修正していた。



### gcc-ia16

gcc本家から[waitpid関係のmingw向け修正](https://gcc.gnu.org/git/?p=gcc.git;a=commit;h=1ab4db9379e5096a04c4c68b9edfef9c938cf3b5)をバックポート（Linuxホストオンリーの場合は当然不要）



## ビルド手順（Windows用のクロスビルド）

基本的には公式のREADME.md通りのはずだけど、そんなにメンテナンスされてないと思われ…

そのままだといろいろ足りないので、適当に追加したり。



### prereqs-windows

gccの --input-charset と --exec-charset が使いたかったので、GNU libiconvを静的リンクすることにした。
バイナリサイズがひとつ当たり 1M バイト程度増える。現在の Windows 環境なら誤差といえる。
（msys2専用でいいなら、msys2側のlibiconv.dllを使うようにすればサイズは節約できる）

あとは prefix の下からコピーしただけだとうまく入らないものを適当に prefix-windows に make install する。



### redist-windows(-tmp)

昔はあったような気がしたけど気のせいだったかもしれない…

シンプルに prefix-windows の下を固めるのを作った。Windows上だとリンクを使わない方がうれしい（≒使われるとうまく動かないことがある）ことが多いので tar -h --hard-dereference ですべて実ファイルにしてみた。

ところで16ビットDOSエクステンダ版のバイナリビルド（-mdosx）って Windows や djgpp だとできない気がする（内部的にシェルスクリプト elf2dosx を実行している）。どうしたもんですかね…



## ビルド手順（djgpp用のクロスビルド）

基本的には公式のREADME.md通り…だと思う…  
（causeway関係のバイナリが入ってないっぽかったので、newlib方面にむりやりねじこんでみた）

あとlibiconvは入れてない（少なくとも純正DOS環境において、1Mバイト以上のメモリ消費量増加は無視できる問題ではない）。



### redist-djgpp

本家は7zipのUltraモード (-mx=9) で圧縮したzipファイルを作っている。展開には7zipが必要となる。
lzmaの展開には少なくとも辞書サイズ分のメモリが必要であり、-mx=9で圧縮したlzmaの辞書サイズは64～256Mバイトとなる。
つまり搭載メモリが64Mバイト以下の純正DOS環境でファイルの展開を行ってしまった場合、絶望的な事態を引き起こす可能性が高い。
（このことが問題になった記憶がないのだが、みんな Windows とか Linux上で展開しているのだろうか…？）

ということで辞書サイズを2Mバイトに制限するスイッチを追加した (-md=2m)。これにより出来上がるzipファイルのサイズが10%程度増加する。

