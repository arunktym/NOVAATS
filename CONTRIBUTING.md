## Contributing guidelines

* People use this radio in different ways and prefer different interfaces. Not every idea fits one firmware, so please open an issue to discuss a larger change before you write it.
* Bug reports, questions and feature ideas go to the [issue tracker](https://github.com/arunktym/NOVAATS/issues). Include the firmware version from Settings → About and your board version.
* Pull requests are welcome, especially corrections and new cities for the station lists in `NOVAATS/Presets.cpp`. They are not guaranteed to be accepted.
* Before you send a change, read the Development page (`docs/source/development.md`): build all three variants, run `make -C NOVAATS test` and the repository checks, and add a changelog fragment for anything a user would notice.
* You are welcome to make your own fork. The MIT licence only asks that the notices in `LICENSE` and `THIRD_PARTY.md` stay with it.
