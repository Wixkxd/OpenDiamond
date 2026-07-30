{
    new WEBucketTool(opend, this, state),
#if OPEND_EDITION == OPEND_EDITION_DEV
    new WEBuildersWandTool(opend, this, state),
#endif
    new WEClockTool(opend, this, state),
#if OPEND_EDITION == OPEND_EDITION_DEV
    new WEDiamondAxeTool(opend, this, state),
#endif
    new WEDiamondPickaxeTool(opend, this, state),
    new WEDiamondShovelTool(opend, this, state),
    new WEGoldenPickaxeTool(opend, this, state),
    new WEGoldenShovelTool(opend, this, state),
    new WEIronAxeTool(opend, this, state),
    new WEIronPickaxeTool(opend, this, state),
    new WEStickTool(opend, this, state),
    new WEStoneAxeTool(opend, this, state),
    new WEStoneHoeTool(opend, this, state),
    new WEStoneShovelTool(opend, this, state),
    new WETallGrassTool(opend, this, state),
    new WETorchTool(opend, this, state),
    new WEWoodenAxeTool(opend, this, state),
    new WEWoodenHoeTool(opend, this, state),
    new WEWoodenPickaxeTool(opend, this, state),
    new WEWoodenShovelTool(opend, this, state)
};
