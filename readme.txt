～ メスイサ対応！「かに道楽」 ～

「かに道楽」はObsoNET互換のMSX・10baseT・イーサネット(半二重)・アダプターです。
InterNestor Lite(https://www.konamiman.com/msx/msx-e.html#inl2)を使用する事によりMSXをインターネット接続する事ができます。

* 基本的にObsoNET/ObsoNET2と同等の物体ですが以下の点が異なります。

1. MACアドレス
ObsoNET: EEPROMから読み出し
「かに道楽」: BIOSから読み出し(専用ツールでBIOSファイルにMACアドレスを注入します)

2. BIOS書込み方法
ObsoNET: 専用DOSツールで書き込み
「かに道楽」: USBケーブルを使用してPCから書き込み

3. フラッシュメモリ
ObsoNET: バンク切替機構があり16Kバイトを超えるフラッシュメモリ領域にアクセスすることが出来る
「かに道楽」: アクセス可能なフラッシュメモリ領域はBIOS用の16Kバイトに限られる

4. LEDの機能
ObsoNET: LINK状態とアクティブ状態を示す
「かに道楽」: 送信(黄)と受信(緑)状態を示す

5. NE2000レジスターのレイアウト
ObsoNET: 0xbfe0-0xbfffにミラーがある
「かに道楽」: ObsoNET2と同仕様(ObsoNETにある0xbfe0-0xbfffのミラーが無い)

何れにしても問題になる事は無いと思います。

* ファームウェア＆BIOS書込み方法

1. まずBIOSファイルに任意のMACアドレスを注入する

ObsoNET2のページ(https://www.caro.su/msx/eth4msx.htm)からbios13on.zip(https://www.caro.su/msx/eth4msx/bios13on.zip)をダウンロードする。
ここのinjector以下にあるinjector.exeを使用してzipファイルに含まれるbios13.rom(16Kバイトのもの)にMACアドレスを注入する。

injector.exeの使い方
	injector.exe <MACアドレス> <入力BIOSファイル> <出力BIOSファイル>

例: windowsコマンドプロンプト上で
        injector.exe 00:11:22:33:44:55 bios13.rom bios13_with_mac.rom

	※ bios13.romにアドレス00:11:22:33:44:55を注入したものがbios13_with_mac.romに出力されます。

MACアドレスはネットワーク内で被らないものであれば適当で構いませんが最初のバイトの最下位ビットは指定に関わりなく強制的に0とします。(そういうルールの為)

※ konamiman氏のページ(https://www.konamiman.com/msx/msx-e.html#obsonet)にあるBIOS 1,3も使用可能ですがスロット構成により
inl.comが「かに道楽」を検出しない場合があるようです。私の環境では「かに道楽」がNextorより前のスロットにあるとNGでした。

2. douraku.binファイルの後ろに1で作成したbios13_with_mac.romを連結する

unixのcatコマンドを使用する例
$ cat douraku.bin bios13_with_mac.rom > firmware.bin

windowsのcopyコマンドを使用する例
>copy /b douraku.bin + bios13_with_mac.rom firmware.bin

3. uf2conv.exeを用いて2で作成したfirmware.binをuf2ファイルに変換します。

例: windowsコマンドプロンプト上で
uf2conv.exe firmware.bin firmware.uf2

uf2conv.exeはhttps://github.com/piigaa-densetu-two-dai/MSXpi_typeAにあります。

4. MSXに刺さっていない状態の「かに道楽」をブートモードでPCに接続します。

「かに道楽」のBOOTSELボタンを押しながらPCとUSB接続して下さい。
接続が成功するとドライブが認識されます。

5. 「かに道楽」に3で作成したfirmware.uf2ファイルを書き込みします。

4で認識されたドライブにfirmware.uf2をドラッグアンドドロップ(コピー)します。
コピーが完了するとドライブが見えなくなります。

6. 書込みが終わったらPCから外して完了

注意：PCとの接続中は「かに道楽」入力端子がフロート状態となります。
あまり良い状態ではないので長時間のPC接続は避けてください。

* 御注意
回路を簡素にする為に信号電圧レベル変換回路を省略しています
RP2040のIOピン(プラス側にダイオードが入っていないピンのみ)をMSXのスロット端子に直結しています。
実質的に問題ないであろう事を確認していますが定格外の使い方をしているのでその辺自己責任でお願いします。
