# SysNet1Project3LizardsAndCats

**TO DO**

KEY
[ ] = incomplete
[-] = started 
[p] = pending testing
[x] = completed
-- notes

[p] Cat Threads
    [p] Run()
    [p] Wait()
    [p] catThread()
        -- use locks to block access to shared data

[p] Lizard Threads
    [p] sago2MonkeyGrassIsSafe()
        -- check unidirectional
        -- check cross sem
    [p] crossSago2MonkeyGrass()
        -- use locks to block access to shared data
    [p] madeIt2MonkeyGrass()
    [p] monkeyGrass2SagoIsSafe()
        -- check unidirectional
        -- check cross sem
    [p] crossMonkeyGrass2Sago()
        -- use locks to block access to shared data
    [p] madeIt2Sago()
    [p] lizardThread(Lizard *aLizard)

[ ] Main()
    [ ] Declare local variables
    [p] Initialize locks/semaphores
    [p] Create cat threads
    [ ] Wait for threads to terminate
    [ ] Delete locks and semaphores
    [ ] Delete cats and lizards
