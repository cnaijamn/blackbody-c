# blackbody-c

黒体放射のCライブラリを作成しました。
- FreeBSD
- C言語

## コンパイル
```sh
cd src/
make
```

`/usr/local/`に置きたい場合:
```sh
sudo cp lib/libblackbody.so lib/libplutchik.so.1 /usr/local/lib/
sudo cp lib/blackbody.h /usr/local/include/
sudo cp lib/libblackbody.pc /usr/local/libdata/pkgconfig/
```

自分専用に置きたい場合: (`$HOME/.diy/`)
```sh
pushd ..
csh set-my-diy.csh
popd

# csh/tcsh なら .cshrc に追加
vi ~/.cshrc
--------------------
set DIY = $HOME/.diy
if (-d $DIY) then
        # bin
        setenv PATH $DIY/bin:$PATH
        # lib
        if ($?LD_LIBRARY_PATH) then
                setenv LD_LIBRARY_PATH $DIY/lib:$LD_LIBRARY_PATH
        else
                setenv LD_LIBRARY_PATH $DIY/lib
        endif
        # pkgconf
        alias pkgconf   pkgconf --define-prefix
        if ($?PKG_CONFIG_PATH) then
                setenv PKG_CONFIG_PATH $DIY/libdata/pkgconfig:$PKG_CONFIG_PATH
        else
                setenv PKG_CONFIG_PATH $DIY/libdata/pkgconfig
        endif
endif
--------------------
```

削除するなら:
```sh
make clean
# もしくは
make cleandir
```

## テスト
```sh
% cd test/
% cc -o blackbody_test blackbody_test.c `pkgconf --cflags --libs libblackbody`
% ./blackbody_test
blackbody_test.png
```
出力したPNGファイルをツールなどで確認してください。

![Test Image](sample.png)
