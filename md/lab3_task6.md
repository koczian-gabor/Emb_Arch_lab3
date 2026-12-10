## Task6

`GPT answer`

Task 6 – ADC mintablokk beolvasása FIFO-val és DMA-val
1. A feladat célja

A feladat célja az ADC FIFO és a DMA együttműködésének megismerése. A DMA segítségével az ADC által előállított minták közvetlenül a memóriában található bufferbe kerülnek, így a CPU-nak nem kell minden mintát külön átmásolnia.

A program a joystick X tengelyének analóg jelét olvassa a GP26 / ADC0 bemeneten keresztül. Ehhez nincs szükség extra jumperre vagy további bekötésre.

A mérések során három konfigurációt vizsgáltam:

Baseline: alapkonfiguráció.
Megnövelt blokkok közötti szünet: CAPTURE_GAP_US=1000.
Megnövelt feldolgozási terhelés: PROCESS_REPEATS=64.

A mérések célja annak megfigyelése, hogy a blokkok közötti várakozás és a CPU feldolgozási ideje hogyan befolyásolja a teljes rendszer áteresztőképességét.

2. Előzetes számítás

A program 50 000 mintát kér másodpercenként.

Egy minta időtartama:

T=150000=20 μs

Egy blokk 256 mintából áll. Az első és az utolsó minta között 255 időköz van:

255⋅20 μs=5100 μs

Ez körülbelül 5,1 ms.

A teljes blokk névleges időtartama:

256⋅20 μs=5120 μs=5,12 ms

A memóriaigény:

256⋅sizeof(uint16_t)

Mivel egy uint16_t 2 bájt:

256⋅2=512 byte

Tehát a buffer 512 bájt memóriát foglal.

A teljes batch időtartama nagyobb, mint a tiszta mintavételi idő, mert a CPU feldolgozza az adatokat, és bizonyos konfigurációkban a program várakozási időt is beiktat.

Ezért a teljes batch alapján számított megtartott mintavételi sebesség várhatóan kisebb lesz a kért 50 kS/s értéknél.

3. A program működése

A program a következő beállításokat használja:

ADC bemenet: GP26 / ADC0.
Kért mintavételi frekvencia: 50 kS/s.
Egy blokk mérete: 256 minta.
Egy jelentés: 100 blokk.
Egy blokk memóriaigénye: 512 bájt.

Az ADC az elkészült mintákat először a FIFO-ba helyezi. A DMA ezeket automatikusan továbbítja a samples memóriatömbbe.

A DMA konfigurációja:

c
channel_config_set_transfer_data_size(&cfg, DMA_SIZE_16);
channel_config_set_read_increment(&cfg, false);
channel_config_set_write_increment(&cfg, true);
channel_config_set_dreq(&cfg, DREQ_ADC);


A DMA_SIZE_16 azt jelenti, hogy egy adatátvitel 16 bites.

A read_increment(false) miatt a DMA mindig ugyanarról az ADC FIFO regiszterről olvas. Erre azért van szükség, mert az ADC FIFO egy fix memóriacímű hardverregiszter.

A write_increment(true) biztosítja, hogy minden új minta a memóriatömb következő elemébe kerüljön.

A DREQ_ADC segítségével a DMA az ADC FIFO adatátviteli kéréséhez igazítja az adatmozgatást.

A DMA befejezését a következő utasítás várja meg:

c
dma_channel_wait_for_finish_blocking(channel);


Ezután a program leállítja az ADC-t:

c
adc_run(false);


Csak a DMA befejezése után kezdődik meg a CPU által végzett feldolgozás.

4. Buffer-tulajdonlás

A buffer használata során három fő állapot különíthető el:

text
AVAILABLE
    |
    v
DMA WRITING
    |
    v
CPU READING
    |
    v
AVAILABLE


Az állapotok jelentése:

AVAILABLE: A buffer szabad, új adatgyűjtés indítható.
DMA WRITING: A DMA tölti a mintákat a memóriába. A CPU még nem dolgozhatja fel a blokkot.
CPU READING: A DMA befejezte az átvitelt, így a CPU feldolgozhatja az adatokat.
AVAILABLE: A CPU befejezte a feldolgozást, ezért a következő adatgyűjtés elindulhat.

Ha a DMA akkor kezdene újra írni a bufferbe, amikor a CPU még olvassa azt, akkor az adatok felülíródhatnának. Így a CPU hibás, részben régi, részben új adatokat tartalmazó blokkot dolgozhatna fel.

A jelenlegi program ezt úgy kerüli el, hogy megvárja a DMA befejezését, feldolgozza a teljes blokkot, és csak ezután indítja el a következő adatgyűjtést.

5. Mérési eredmények

Mindhárom konfiguráció esetén 100 blokk feldolgozása történt egy jelentésben. A táblázatok három reprezentatív mérést tartalmaznak.

5.1. Baseline – alapkonfiguráció

Beállítások:

c
#define CAPTURE_GAP_US 0u
#define PROCESS_REPEATS 64u


Mérési eredmények:

Mérési érték	1. mérés	2. mérés	3. mérés
capture_us	511095	511103	511096
process_us	2700	2700	2700
batch_us	513994	514002	513995
retained_sps	49806.0	49805.3	49805.9
conversion_errors	0	0	0

Az átlagos megtartott mintavételi sebesség:

retained_sps≈49805.7

Ez nagyon közel van az előírt 50 000 minta/s értékhez.

A feldolgozási idő mindössze körülbelül 2,7 ms volt 100 blokk esetén.

A conversion_errors=0 azt jelenti, hogy a program nem észlelt konverziós hibajelző bitet a feldolgozott mintákban.

Ez azonban önmagában nem bizonyítja, hogy egyetlen minta sem veszett el, vagy hogy a FIFO minden esetben folyamatosan működött.

5.2. CAPTURE_GAP_US = 1000

A második konfigurációban minden blokk feldolgozása után 1000 µs várakozási időt iktattam be.

Beállítások:

c
#define CAPTURE_GAP_US 1000u
#define PROCESS_REPEATS 64u


Mérési eredmények:

Mérési érték	1. mérés	2. mérés	3. mérés
capture_us	511298	511292	511294
process_us	2700	2700	2700
batch_us	613999	613993	613994
retained_sps	41693.9	41694.3	41694.2
conversion_errors	0	0	0

Az átlagos megtartott mintavételi sebesség:

retained_sps≈41694.1

A baseline konfigurációhoz képest jelentős csökkenés figyelhető meg.

A program 100 blokkot dolgoz fel, és minden blokk után 1000 µs szünetet tart.

A teljes hozzáadott várakozási idő:

100⋅1000 μs=100000 μs

Ez összesen 100 ms többletidőt jelent batchenként.

A mintavétel ideje továbbra is körülbelül 511 ms, de a teljes batch időtartama körülbelül 614 ms lett.

Ez jól mutatja, hogy a blokkok közötti várakozás csökkenti a teljes rendszer által másodpercenként megtartott minták számát.

5.3. PROCESS_REPEATS = 64 – megnövelt feldolgozási terhelés

A harmadik mérésnél a feldolgozási terheléshez tartozó logot használtam.

Beállítások:

c
#define CAPTURE_GAP_US 0u
#define PROCESS_REPEATS 64u


Mérési eredmények:

Mérési érték	1. mérés	2. mérés	3. mérés
capture_us	511702	511690	511689
process_us	78100	78100	78100
batch_us	590001	589989	589988
retained_sps	43389.8	43390.6	43390.7
conversion_errors	0	0	0

Az átlagos megtartott mintavételi sebesség:

retained_sps≈43390.4

A feldolgozási idő körülbelül 78,1 ms-ra növekedett.

Ennek következtében a teljes batch időtartama körülbelül 590 ms lett.

A retained_sps értéke körülbelül 43,4 kS/s-ra csökkent.

A mérés azt mutatja, hogy a hosszabb CPU-feldolgozás csökkenti a teljes rendszer áteresztőképességét, miközben az ADC mintavételi ideje továbbra is körülbelül 511,7 ms marad.

Megjegyzés a konfigurációhoz: A rendelkezésre álló baseline forráskódban is PROCESS_REPEATS=64 szerepel. A harmadik mérés 78,1 ms-os feldolgozási ideje ezért a baseline 2,7 ms-os eredményétől eltérő tényleges futási konfigurációra vagy fordításra utal. A mérési eredményeket külön konfigurációként dokumentáltam, de a pontos eltérést a buildbeállítások ellenőrzésével lehet igazolni.

6. A három konfiguráció összehasonlítása
Konfiguráció	Capture (µs)	Process (µs)	Batch (µs)	Retained SPS
Baseline	511095	2700	513994	49806.0
CAPTURE_GAP_US=1000	511298	2700	613999	41693.9
PROCESS_REPEATS=64	511702	78100	590001	43389.8

A baseline esetén a rendszer közel 50 kS/s sebességgel tartotta meg a mintákat.

A CAPTURE_GAP_US=1000 beállításnál a blokkok közötti várakozás jelentősen megnövelte a batch időtartamát.

A harmadik konfigurációban a feldolgozási idő növekedése miatt szintén csökkent a teljes rendszer áteresztőképessége.

A mérésekből látható, hogy nemcsak az ADC mintavételi frekvenciája határozza meg a rendszer teljesítményét, hanem a CPU feldolgozási ideje és a blokkok közötti várakozás is.

7. Miért fontos a DREQ és a DMA?

A DREQ segítségével a DMA az ADC FIFO adatátviteli kéréséhez igazítja az adatmozgatást.

Ennek előnyei:

A CPU-nak nem kell minden mintát külön átmásolnia.
A DMA automatikusan növeli a célmemória címét.
A CPU felszabadul a mintánkénti másolási feladat alól.
A minták előre meghatározott méretű memóriablokkba kerülnek.

A program azonban blokkoló várakozást használ:

c
dma_channel_wait_for_finish_blocking(channel);


Ez azt jelenti, hogy a CPU megvárja az adatgyűjtés végét, és csak utána kezdi el a feldolgozást.

Tehát ebben a programban nincs valódi párhuzamos feldolgozás és adatgyűjtés.

Egy ping-pong buffer rendszerben két külön buffer használható felváltva: az egyikbe a DMA ír, miközben a CPU a másikat dolgozza fel. Ez nagyobb áteresztőképességet biztosíthat.

8. In-frame mintavételi sebesség és retained_sps

A két érték nem ugyanazt jelenti.

In-frame mintavételi sebesség:

Azt mutatja meg, hogy az ADC milyen gyorsan állítja elő a mintákat az adatgyűjtés során.

A kért érték:

50000 samples/s

Retained_sps:

Azt mutatja meg, hogy a teljes batch időtartama alatt másodpercenként hány mintát sikerül rögzíteni és megtartani.

A számítása:

retained_sps=100⋅256⋅1000000batch_us

A batch időtartama tartalmazza a mintavételt, a CPU feldolgozását és a beállított blokkok közötti szüneteket.

Ezért a retained_sps értéke kisebb lehet, mint az ADC tényleges mintavételi sebessége.

9. Összegzés

A feladat során megismertem az ADC FIFO és a DMA együttműködését.

A DMA lehetővé teszi, hogy az ADC által előállított minták közvetlenül a memóriába kerüljenek, így a CPU-nak nem kell minden mintát egyenként átmásolnia.

A 256 elemű buffer 512 bájt memóriát használ.

A baseline mérésben a rendszer körülbelül 49 806 mintát tartott meg másodpercenként, ami közel van az elvárt 50 kS/s értékhez.

A blokkok közötti 1000 µs szünet jelentősen csökkentette az áteresztőképességet. A hosszabb CPU-feldolgozás szintén csökkentette a retained_sps értékét.

A legfontosabb tanulság, hogy a DMA önmagában nem garantál folyamatos, megszakítás nélküli adatgyűjtést. A teljes rendszer teljesítményét az adatgyűjtés, a feldolgozás és a várakozási idők együtt határozzák meg.

A buffer tulajdonjogának helyes kezelése különösen fontos, mert a DMA nem írhatja felül azokat az adatokat, amelyeket a CPU még feldolgoz.